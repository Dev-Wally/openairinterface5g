/*
 * Licensed to the OpenAirInterface (OAI) Software Alliance under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.
 * The OpenAirInterface Software Alliance licenses this file to You under
 * the OAI Public License, Version 1.1  (the "License"); you may not use this file
 * except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.openairinterface.org/?page_id=698
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *-------------------------------------------------------------------------------
 * For more information about the OpenAirInterface (OAI) Software Alliance:
 *      contact@openairinterface.org
 */

#include "common/oai_version.h"
#include "common/utils/simple_executable.h"
#include "openair2/COMMON/positioning_nr_paramdef.h"
#include "openair1/PHY/defs_gNB.h"
#include "executables/softmodem-common.h"
#include "common/utils/ocp_itti/intertask_interface.h"
#include "openair3/ocp-gtpu/gtp_itf.h"
#include "common/ran_context.h"
#include "nfapi/oai_integration/vendor_ext.h"
#include "openair2/F1AP/f1ap_common.h"
#include "openair2/F1AP/f1ap_ids.h"
#include "openair2/GNB_APP/gnb_config.h"
#include "openair2/GNB_APP/gnb_paramdef.h"
#include "openair2/GNB_APP/gnb_config.h"
#include "openair3/SCTP/sctp_default_values.h"
#include "openair3/NRPPA/nrppa_gNB.h"

RAN_CONTEXT_t RC;
THREAD_STRUCT thread_struct;
uint64_t downlink_frequency[MAX_NUM_CCs][4];
int32_t uplink_frequency_offset[MAX_NUM_CCs][4];
int oai_exit = 0;
instance_t CUuniqInstance = 0;

void exit_function(const char *file, const char *function, const int line, const char *s, const int assert)
{
  if (assert) {
    abort();
  } else {
    sleep(1); // allow other threads to exit first
    exit(EXIT_SUCCESS);
  }
}

nfapi_mode_t nfapi_mod = -1;
void nfapi_setmode(nfapi_mode_t nfapi_mode)
{
  nfapi_mod = nfapi_mode;
}
nfapi_mode_t nfapi_getmode(void)
{
  return nfapi_mod;
}

ngran_node_t get_node_type()
{
  return ngran_gNB_CUUP;
}

static uint8_t set_plmn_config(plmn_id_t *p, uint8_t idx)
{
  char gnbpath[MAX_OPTNAME_SIZE * 2 + 8];
  snprintf(gnbpath, sizeof(gnbpath), "%s.[%i]", GNB_CONFIG_STRING_GNB_LIST, idx);
  GET_PARAMS_LIST(PLMNParamList, PLMNParams, GNBPLMNPARAMS_DESC, GNB_CONFIG_STRING_PLMN_LIST, gnbpath, PLMNPARAMS_CHECK);
  uint8_t num_plmn = PLMNParamList.numelt;
  AssertFatal(num_plmn >= 1 && num_plmn <= 6, "The number of PLMN IDs must be in [1,6], but is %d\n", num_plmn);
  for (int l = 0; l < num_plmn; ++l) {
    plmn_id_t *plmn = &p[l];
    plmn->mcc = *PLMNParamList.paramarray[l][GNB_MOBILE_COUNTRY_CODE_IDX].uptr;
    plmn->mnc = *PLMNParamList.paramarray[l][GNB_MOBILE_NETWORK_CODE_IDX].uptr;
    plmn->mnc_digit_length = *PLMNParamList.paramarray[l][GNB_MNC_DIGIT_LENGTH].u8ptr;
    AssertFatal((plmn->mnc_digit_length == 2) || (plmn->mnc_digit_length == 3), "BAD MNC DIGIT LENGTH %d", plmn->mnc_digit_length);
  }
  return num_plmn;
}

static uint16_t set_snssai_config(nssai_t *nssai, const int max_num_ssi, uint8_t k, uint8_t l)
{
  char snssaistr[MAX_OPTNAME_SIZE * 2 + 8];
  snprintf(snssaistr, sizeof(snssaistr), "%s.[%i].%s.[%i]", GNB_CONFIG_STRING_GNB_LIST, k, GNB_CONFIG_STRING_PLMN_LIST, l);
  GET_PARAMS_LIST(SNSSAIParamList,
                  SNSSAIParams,
                  GNBSNSSAIPARAMS_DESC,
                  GNB_CONFIG_STRING_SNSSAI_LIST,
                  snssaistr,
                  SNSSAIPARAMS_CHECK);
  uint16_t num_ssi = SNSSAIParamList.numelt;
  AssertFatal(num_ssi < max_num_ssi, "S-NSSAI size %d exceeds the max array size %d", num_ssi, max_num_ssi);
  for (int s = 0; s < num_ssi; ++s) {
    nssai[s].sst = *SNSSAIParamList.paramarray[s][GNB_SLICE_SERVICE_TYPE_IDX].uptr;
    // SD is optional
    // 0xffffff is "no SD", see 23.003 Sec 28.4.2
    nssai[s].sd = *SNSSAIParamList.paramarray[s][GNB_SLICE_DIFFERENTIATOR_IDX].uptr;
    AssertFatal(nssai[s].sd <= 0xffffff, "SD cannot be bigger than 0xffffff, but is %d\n", nssai[s].sd);
  }
  return num_ssi;
}

int RCconfig_NR_NG(MessageDef *msg_p, uint32_t i)
{
  int j, k = 0;
  int gnb_id;

  char *gnb_ipv4_address_for_NGU = NULL;
  uint32_t gnb_port_for_NGU = 0;
  char *gnb_ipv4_address_for_S1U = NULL;
  uint32_t gnb_port_for_S1U = 0;

  GET_PARAMS(GNBSParams, GNBSPARAMS_DESC, NULL);
  AssertFatal(i < GNBSParams[GNB_ACTIVE_GNBS_IDX].numelt,
              "Failed to parse config file %s, %uth attribute %s \n",
              RC.config_file_name,
              i,
              GNB_CONFIG_STRING_ACTIVE_GNBS);

  if (GNBSParams[GNB_ACTIVE_GNBS_IDX].numelt > 0) {
    // Output a list of all gNBs.
    GET_PARAMS_LIST(GNBParamList, GNBParams, GNBPARAMS_DESC, GNB_CONFIG_STRING_GNB_LIST, NULL);
    if (GNBParamList.numelt > 0) {
      for (k = 0; k < GNBParamList.numelt; k++) {
        if (GNBParamList.paramarray[k][GNB_GNB_ID_IDX].uptr == NULL) {
          // Calculate a default gNB ID
          if (IS_SA_MODE(get_softmodem_params())) {
            uint32_t hash;

            hash = ngap_generate_gNB_id();
            gnb_id = k + (hash & 0xFFFFFF8);
          } else {
            gnb_id = k;
          }
        } else {
          gnb_id = *(GNBParamList.paramarray[k][GNB_GNB_ID_IDX].uptr);
        }

        // search if in active list
        for (j = 0; j < GNBSParams[GNB_ACTIVE_GNBS_IDX].numelt; j++) {
          if (strcmp(GNBSParams[GNB_ACTIVE_GNBS_IDX].strlistptr[j], *(GNBParamList.paramarray[k][GNB_GNB_NAME_IDX].strptr)) == 0) {
            char aprefix[MAX_OPTNAME_SIZE * 2 + 8];
            NGAP_REGISTER_GNB_REQ(msg_p).gNB_id = gnb_id;

            if (strcmp(*(GNBParamList.paramarray[k][GNB_CELL_TYPE_IDX].strptr), "CELL_MACRO_GNB") == 0) {
              NGAP_REGISTER_GNB_REQ(msg_p).cell_type = CELL_MACRO_GNB;
            } else if (strcmp(*(GNBParamList.paramarray[k][GNB_CELL_TYPE_IDX].strptr), "CELL_HOME_GNB") == 0) {
              NGAP_REGISTER_GNB_REQ(msg_p).cell_type = CELL_HOME_ENB;
            } else {
              AssertFatal(0,
                          "Failed to parse gNB configuration file %s, gnb %u unknown value \"%s\" for cell_type choice: "
                          "CELL_MACRO_GNB or CELL_HOME_GNB !\n",
                          RC.config_file_name,
                          i,
                          *(GNBParamList.paramarray[k][GNB_CELL_TYPE_IDX].strptr));
            }

            NGAP_REGISTER_GNB_REQ(msg_p).gNB_name = strdup(*(GNBParamList.paramarray[k][GNB_GNB_NAME_IDX].strptr));
            NGAP_REGISTER_GNB_REQ(msg_p).tac = *GNBParamList.paramarray[k][GNB_TRACKING_AREA_CODE_IDX].uptr;
            AssertFatal(!GNBParamList.paramarray[k][GNB_MOBILE_COUNTRY_CODE_IDX_OLD].strptr
                            && !GNBParamList.paramarray[k][GNB_MOBILE_NETWORK_CODE_IDX_OLD].strptr,
                        "It seems that you use an old configuration file. Please change the existing\n"
                        "    tracking_area_code  =  \"1\";\n"
                        "    mobile_country_code =  \"208\";\n"
                        "    mobile_network_code =  \"93\";\n"
                        "to\n"
                        "    tracking_area_code  =  1; // no string!!\n"
                        "    plmn_list = ( { mcc = 208; mnc = 93; mnc_length = 2; } )\n");
            // PLMN
            plmn_id_t p[PLMN_LIST_MAX_SIZE] = {0};
            NGAP_REGISTER_GNB_REQ(msg_p).num_plmn = set_plmn_config(p, 0);
            for (int l = 0; l < NGAP_REGISTER_GNB_REQ(msg_p).num_plmn; ++l) {
              NGAP_REGISTER_GNB_REQ(msg_p).plmn[l].plmn = p[l];
              // SNSSAI
              NGAP_REGISTER_GNB_REQ(msg_p).plmn[l].num_nssai =
                  set_snssai_config(NGAP_REGISTER_GNB_REQ(msg_p).plmn[l].s_nssai, 8, k, l);
            }
            NGAP_REGISTER_GNB_REQ(msg_p).default_drx = 0;
            // NG
            snprintf(aprefix, sizeof(aprefix), "%s.[%i]", GNB_CONFIG_STRING_GNB_LIST, k);
            GET_PARAMS_LIST(NGParamList, NGParams, GNBNGPARAMS_DESC, GNB_CONFIG_STRING_AMF_IP_ADDRESS, aprefix);
            NGAP_REGISTER_GNB_REQ(msg_p).nb_amf = 0;

            for (int l = 0; l < NGParamList.numelt; l++) {
              NGAP_REGISTER_GNB_REQ(msg_p).nb_amf += 1;
              strcpy(NGAP_REGISTER_GNB_REQ(msg_p).amf_ip_address[l].ipv4_address,
                     *(NGParamList.paramarray[l][GNB_AMF_IPV4_ADDRESS_IDX].strptr));
              NGAP_REGISTER_GNB_REQ(msg_p).amf_ip_address[j].ipv4 = 1;
              NGAP_REGISTER_GNB_REQ(msg_p).amf_ip_address[j].ipv6 = 0;
              /* if no broadcasst_plmn array is defined, fill default values */
              if (NGAP_REGISTER_GNB_REQ(msg_p).broadcast_plmn_num[l] == 0) {
                NGAP_REGISTER_GNB_REQ(msg_p).broadcast_plmn_num[l] = NGAP_REGISTER_GNB_REQ(msg_p).num_plmn;
                for (int el = 0; el < NGAP_REGISTER_GNB_REQ(msg_p).num_plmn; ++el)
                  NGAP_REGISTER_GNB_REQ(msg_p).broadcast_plmn_index[l][el] = el;
              }
            }

            // SCTP SETTING
            NGAP_REGISTER_GNB_REQ(msg_p).sctp_out_streams = SCTP_OUT_STREAMS;
            NGAP_REGISTER_GNB_REQ(msg_p).sctp_in_streams = SCTP_IN_STREAMS;
            if (IS_SA_MODE(get_softmodem_params())) {
              snprintf(aprefix, sizeof(aprefix), "%s.[%d].%s", GNB_CONFIG_STRING_GNB_LIST, k, GNB_CONFIG_STRING_SCTP_CONFIG);
              GET_PARAMS(SCTPParams, GNBSCTPPARAMS_DESC, aprefix);
              NGAP_REGISTER_GNB_REQ(msg_p).sctp_in_streams = (uint16_t) * (SCTPParams[GNB_SCTP_INSTREAMS_IDX].uptr);
              NGAP_REGISTER_GNB_REQ(msg_p).sctp_out_streams = (uint16_t) * (SCTPParams[GNB_SCTP_OUTSTREAMS_IDX].uptr);
            }

            // NETWORK_INTERFACES
            snprintf(aprefix,
                     sizeof(aprefix),
                     "%s.[%d].%s",
                     GNB_CONFIG_STRING_GNB_LIST,
                     k,
                     GNB_CONFIG_STRING_NETWORK_INTERFACES_CONFIG);
            GET_PARAMS(NETParams, GNBNETPARAMS_DESC, aprefix);
            if (NETParams[GNB_IPV4_ADDRESS_FOR_NG_AMF_IDX].strptr != NULL) {
              char *cidr = *(NETParams[GNB_IPV4_ADDRESS_FOR_NG_AMF_IDX].strptr);
              char *save = NULL;
              char *address = strtok_r(cidr, "/", &save);
              strcpy(NGAP_REGISTER_GNB_REQ(msg_p).gnb_ip_address.ipv4_address, address);
              LOG_I(GNB_APP, "Parsed IPv4 address for NG AMF: %s\n", address);
            }

            NGAP_REGISTER_GNB_REQ(msg_p).gnb_ip_address.ipv6 = 0;
            NGAP_REGISTER_GNB_REQ(msg_p).gnb_ip_address.ipv4 = 1;

            break;
          }
        }
      }
    }
  }
  return 0;
}

configmodule_interface_t *uniqCfg = NULL;

void RCconfig_nr_positioning(void)
{
  positioning_config_t *positioning_config = NULL;
  paramdef_t POSITIONING_Params[] = POSITIONING_PARAMS_DESC;
  paramlist_def_t POSITIONING_ParamList = {CONFIG_STRING_POSITIONING_CONFIG, NULL, 0};
  if (RC.gNB == NULL) {
    RC.gNB = (PHY_VARS_gNB **)malloc((1 + NUMBER_OF_gNB_MAX) * sizeof(PHY_VARS_gNB *));
    LOG_I(NR_PHY, "RC.gNB = %p\n", RC.gNB);
    memset(RC.gNB, 0, (1 + NUMBER_OF_gNB_MAX) * sizeof(PHY_VARS_gNB *));
  }

  config_getlist(config_get_if(), &POSITIONING_ParamList, POSITIONING_Params, sizeofArray(POSITIONING_Params), NULL);

  if (POSITIONING_ParamList.numelt > 0) {
    for (int j = 0; j < RC.nb_nr_L1_inst; j++) {
      if (RC.gNB[j] == NULL) {
        RC.gNB[j] = (PHY_VARS_gNB *)malloc(sizeof(PHY_VARS_gNB));
        LOG_I(NR_PHY, "RC.gNB[%d] = %p\n", j, RC.gNB[j]);
        memset(RC.gNB[j], 0, sizeof(PHY_VARS_gNB));
        RC.gNB[j]->Mod_id = j;
      }
      positioning_config = &RC.gNB[j]->positioning_config;
      positioning_config->NumTRPs = *(POSITIONING_ParamList.paramarray[j][POSITIONING_NUM_TRPS].uptr);
      for (int l = 0; l < POSITIONING_ParamList.paramarray[j][POSITIONING_TRP_IDS_LIST].numelt; l++) {
        positioning_config->TRPIDs[l] = POSITIONING_ParamList.paramarray[j][POSITIONING_TRP_IDS_LIST].uptr[l];
      }
      for (int l = 0; l < POSITIONING_ParamList.paramarray[j][POSITIONING_TRP_X_AXIS_LIST].numelt; l++) {
        positioning_config->TRPxAxis[l] = POSITIONING_ParamList.paramarray[j][POSITIONING_TRP_X_AXIS_LIST].uptr[l];
      }
      for (int l = 0; l < POSITIONING_ParamList.paramarray[j][POSITIONING_TRP_Y_AXIS_LIST].numelt; l++) {
        positioning_config->TRPyAxis[l] = POSITIONING_ParamList.paramarray[j][POSITIONING_TRP_Y_AXIS_LIST].uptr[l];
      }
      for (int l = 0; l < POSITIONING_ParamList.paramarray[j][POSITIONING_TRP_Z_AXIS_LIST].numelt; l++) {
        positioning_config->TRPzAxis[l] = POSITIONING_ParamList.paramarray[j][POSITIONING_TRP_Z_AXIS_LIST].uptr[l];
      }
      LOG_I(PHY, "-----------------------------------------\n");
      LOG_I(PHY, "Positioning Config for gNB_id %d\n", j);
      LOG_I(PHY, "-----------------------------------------\n");
      LOG_I(PHY, "Number of TRPs \t\t%d\n", positioning_config->NumTRPs);
      for (int i = 0; i < positioning_config->NumTRPs; i++) {
        LOG_I(PHY, "X-axis of TRP ID %d \t\t%d\n", positioning_config->TRPIDs[i], positioning_config->TRPxAxis[i]);
        LOG_I(PHY, "Y-axis of TRP ID %d \t\t%d\n", positioning_config->TRPIDs[i], positioning_config->TRPyAxis[i]);
        LOG_I(PHY, "Z-axis of TRP ID %d \t\t%d\n", positioning_config->TRPIDs[i], positioning_config->TRPzAxis[i]);
      }
      LOG_I(PHY, "-----------------------------------------\n");
    } // for j
  } else {
    LOG_I(PHY, "No " CONFIG_STRING_POSITIONING_CONFIG " configuration found..!!\n");
  }
}

void fill_trp_resp(MessageDef *msg_p, uint8_t transaction_id)
{
  positioning_config_t *positioning_config = &RC.gNB[0]->positioning_config;
  F1AP_TRP_INFORMATION_RESP(msg_p).transaction_id = transaction_id;

  F1AP_TRP_INFORMATION_RESP(msg_p).trp_information_list.trp_information_item_length = positioning_config->NumTRPs;
  uint32_t trp_info_item_len = F1AP_TRP_INFORMATION_RESP(msg_p).trp_information_list.trp_information_item_length;
  F1AP_TRP_INFORMATION_RESP(msg_p).trp_information_list.trp_information_item =
      calloc_or_fail(trp_info_item_len, sizeof(*F1AP_TRP_INFORMATION_RESP(msg_p).trp_information_list.trp_information_item));

  uint8_t trp_info_type_resp_item_len = 3;
  for (int i = 0; i < trp_info_item_len; i++) {
    f1ap_trp_information_t *tRPInformation =
        &F1AP_TRP_INFORMATION_RESP(msg_p).trp_information_list.trp_information_item[i].tRPInformation;
    tRPInformation->tRPInformationTypeResponseList.trp_information_type_response_item_length = trp_info_type_resp_item_len;
    tRPInformation->tRPID = positioning_config->TRPIDs[i];
    f1ap_trp_information_type_response_item_t *trp_info_type_resp_item =
        calloc_or_fail(trp_info_type_resp_item_len, sizeof(*trp_info_type_resp_item));
    tRPInformation->tRPInformationTypeResponseList.trp_information_type_response_item = trp_info_type_resp_item;

    // nrPCI
    trp_info_type_resp_item[0].present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PCI_NR;
    trp_info_type_resp_item[0].choice.pCI_NR = 123 + i;

    // nG_RAN_CGI
    trp_info_type_resp_item[1].present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NG_RAN_CGI;
    trp_info_type_resp_item[1].choice.nG_RAN_CGI.plmn.mcc = 208;
    trp_info_type_resp_item[1].choice.nG_RAN_CGI.plmn.mnc = 92 + i;
    trp_info_type_resp_item[1].choice.nG_RAN_CGI.plmn.mnc_digit_length = 2;
    trp_info_type_resp_item[1].choice.nG_RAN_CGI.nr_cellid = 117 + i;

    // geographicalCoordinates
    trp_info_type_resp_item[2].present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_GEOGRAPHICALCOORDINATES;
    f1ap_geographical_coordinates_t *geographicalCoordinates = &trp_info_type_resp_item[2].choice.geographicalCoordinates;
    f1ap_trp_position_definition_type_t *tRPPositionDefinitionType = &geographicalCoordinates->tRPPositionDefinitionType;
    // referenced
    tRPPositionDefinitionType->present = F1AP_TRP_POSITION_DEFINITION_TYPE_PR_REFERENCED;
    f1ap_trp_position_referenced_t *referenced = &tRPPositionDefinitionType->choice.referenced;
    // coordinate ID
    referenced->referencePoint.present = F1AP_REFERENCE_POINT_PR_COORDINATEID;
    referenced->referencePoint.choice.coordinateID = 2;
    f1ap_trp_reference_point_type_t *referencePointType = &referenced->referencePointType;
    // relative cartesian
    referencePointType->present = F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_CARTESIAN;
    f1ap_relative_cartesian_location_t *trp_pos_cart = &referencePointType->choice.tRPPositionRelativeCartesian;
    // 0 = millimeter
    trp_pos_cart->xYZunit = 0;

    // random reference cartesian coordinates in millimeter
    trp_pos_cart->xvalue = positioning_config->TRPxAxis[i];
    trp_pos_cart->yvalue = positioning_config->TRPyAxis[i];
    trp_pos_cart->zvalue = positioning_config->TRPzAxis[i];
    // testing random values for uncertainity and confidence
    trp_pos_cart->locationUncertainty.horizontalUncertainty = i + 1;
    trp_pos_cart->locationUncertainty.horizontalConfidence = i + 2;
    trp_pos_cart->locationUncertainty.verticalUncertainty = i + 3;
    trp_pos_cart->locationUncertainty.verticalConfidence = i + 4;
  }
}

void *rrc_gnb_task(void *args_p)
{
  MessageDef *msg_p;
  instance_t instance;
  int result;

  itti_mark_task_ready(TASK_RRC_GNB);
  LOG_I(NR_RRC, "Entering main loop of NR_RRC message task\n");

  while (1) {
    // Wait for a message
    itti_receive_msg(TASK_RRC_GNB, &msg_p);
    const char *msg_name_p = ITTI_MSG_NAME(msg_p);
    instance = ITTI_MSG_DESTINATION_INSTANCE(msg_p);
    LOG_D(NR_RRC,
          "RRC GNB Task Received %s for instance %ld from task %s\n",
          ITTI_MSG_NAME(msg_p),
          ITTI_MSG_DESTINATION_INSTANCE(msg_p),
          ITTI_MSG_ORIGIN_NAME(msg_p));
    switch (ITTI_MSG_ID(msg_p)) {
      case TERMINATE_MESSAGE:
        LOG_W(NR_RRC, " *** Exiting NR_RRC thread\n");
        itti_exit_task();
        break;
      case F1AP_TRP_INFORMATION_REQ:
        LOG_I(NR_RRC, "Received TRPInformationRequest transaction_id=%d\n", F1AP_TRP_INFORMATION_REQ(msg_p).transaction_id);
        LOG_I(NR_RRC, "Prepring TRPInformationResponse transaction_id=%d\n", F1AP_TRP_INFORMATION_REQ(msg_p).transaction_id);
        MessageDef *msg_p_resp = itti_alloc_new_message(TASK_RRC_GNB, 0, F1AP_TRP_INFORMATION_RESP);
        fill_trp_resp(msg_p_resp, F1AP_TRP_INFORMATION_REQ(msg_p).transaction_id);
        LOG_I(NR_RRC, "Sending F1AP_TRP_INFORMATION_RESP to TASK_NRPPA\n");
        itti_send_msg_to_task(TASK_NRPPA, 0, msg_p_resp);
        break;
      default:
        LOG_E(NR_RRC, "[gNB %ld] Received unexpected message %s\n", instance, msg_name_p);
        break;
    }
    result = itti_free(ITTI_MSG_ORIGIN_ID(msg_p), msg_p);
    AssertFatal(result == EXIT_SUCCESS, "Failed to free memory (%d)!\n", result);
    msg_p = NULL;
  }
}

int main(int argc, char **argv)
{
  // load the config file
  if ((uniqCfg = load_configmodule(argc, argv, CONFIG_ENABLECMDLINEONLY)) == NULL) {
    exit_fun("[SOFTMODEM] Error, configuration module init failed\n");
  }
  logInit();

  set_softmodem_sighandler();

  // Initialize ITTI tasks
  itti_init(TASK_MAX, tasks_info);

  int rc;
  rc = itti_create_task(TASK_SCTP, sctp_eNB_task, NULL);
  AssertFatal(rc >= 0, "Create task for SCTP failed\n");

  rc = itti_create_task(TASK_NGAP, ngap_gNB_task, NULL);
  AssertFatal(rc >= 0, "Create task for NGAP failed\n");

  rc = itti_create_task(TASK_NRPPA, nrppa_gNB_task, NULL);
  AssertFatal(rc >= 0, "Create task for NRPPA failed\n");

  rc = itti_create_task(TASK_RRC_GNB, rrc_gnb_task, NULL);
  AssertFatal(rc >= 0, "Create task for RRC failed\n");

  MessageDef *msg_p;
  msg_p = itti_alloc_new_message(TASK_GNB_APP, 0, NGAP_REGISTER_GNB_REQ);
  RCconfig_NR_NG(msg_p, 0);

  LOG_I(GNB_APP, "Sending NGAP_REGISTER_GNB_REQ to TASK_NGAP\n");
  itti_send_msg_to_task(TASK_NGAP, 0, msg_p);

  // Set L1 instance count to 1 for standalone tester
  RC.nb_nr_L1_inst = 1;

  RCconfig_nr_positioning();

  printf("TYPE <CTRL-C> TO TERMINATE\n");
  itti_wait_tasks_end(NULL);

  logClean();
  printf("Bye.\n");
  return 0;
}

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

#include "intertask_interface.h"
#include "nrppa_common.h"
#include "nrppa_gNB_TRP_information_transfer_procedures.h"

int nrppa_gNB_handle_trp_information_request(nrppa_gnb_ue_info_t *nrppa_msg_info, NRPPA_NRPPA_PDU_t *pdu)
{
  LOG_I(NRPPA, "Processing Received TRPInformationRequest \n");
  DevAssert(pdu != NULL);
  xer_fprint(stdout, &asn_DEF_NRPPA_NRPPA_PDU, pdu);

  // Forward request to RRC
  MessageDef *msg = itti_alloc_new_message(TASK_RRC_GNB, 0, F1AP_TRP_INFORMATION_REQ);
  f1ap_trp_information_req_t *f1ap_req = &F1AP_TRP_INFORMATION_REQ(msg);

  // Processing Received TRPInformationRequest
  NRPPA_TRPInformationRequest_t *container = NULL;
  NRPPA_TRPInformationRequest_IEs_t *ie = NULL;

  // IE 9.2.3 Message type : mandatory
  container = &pdu->choice.initiatingMessage->value.choice.TRPInformationRequest;

  // IE 9.2.4 nrppatransactionID : mandatory
  f1ap_req->transaction_id = pdu->choice.initiatingMessage->nrppatransactionID;

  // IE TRP List : optional
  NRPPA_FIND_PROTOCOLIE_BY_ID(NRPPA_TRPInformationRequest_IEs_t, ie, container, NRPPA_ProtocolIE_ID_id_TRPList, false);

  if (ie == NULL) {
    f1ap_req->has_trp_list = false;
  } else {
    LOG_W(NRPPA, "TRPInformationRequest IE TRP List : not handled\n");
  }

  // IE TRP Information Type List: mandatory
  // not implemented in oai-lmf
  NRPPA_FIND_PROTOCOLIE_BY_ID(NRPPA_TRPInformationRequest_IEs_t,
                              ie,
                              container,
                              NRPPA_ProtocolIE_ID_id_TRPInformationTypeList,
                              false);

  if (ie == NULL) {
    LOG_W(NRPPA, "TRPInformationRequest IE TRP Information Type List is mandatory but not handled\n");
  } else {
    uint8_t trp_info_type_list_length = ie->value.choice.TRPInformationTypeList.list.count;
    AssertError(trp_info_type_list_length > 0, return false, "at least 1 TRP Information Type must be present");
    f1ap_req->trp_information_type_list.trp_information_type_list_length = trp_info_type_list_length;
    f1ap_trp_information_type_item_t *trp_info_type_item = calloc_or_fail(trp_info_type_list_length, sizeof(*trp_info_type_item));
    f1ap_req->trp_information_type_list.trp_information_type_item = trp_info_type_item;
    for (int i = 0; i < trp_info_type_list_length; i++) {
      trp_info_type_item[i].TRPInformationTypeItem = *ie->value.choice.TRPInformationTypeList.list.array[i];
    }
  }

  LOG_I(NRPPA, "Forwarding to RRC TRPInformationRequest transaction_id=%d\n", f1ap_req->transaction_id);
  itti_send_msg_to_task(TASK_RRC_GNB, 0, msg);
  return 0;
}

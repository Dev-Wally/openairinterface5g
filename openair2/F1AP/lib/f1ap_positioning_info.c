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

#include "f1ap_positioning_info.h"

#include "f1ap_lib_common.h"
#include "f1ap_lib_includes.h"
#include "f1ap_messages_types.h"

#include "common/utils/assertions.h"
#include "openair3/UTILS/conversions.h"
#include "common/utils/oai_asn1.h"
#include "common/utils/utils.h"
#include "common/utils/ds/byte_array.h"

static void encode_srs_config(F1AP_SRSConfig_t *f1_sRSConfig, f1ap_srs_config_t *sRSConfig)
{
  // optional: sRSResource_List
  if (sRSConfig->sRSResource_List) {
    f1ap_srs_resource_list_t *srs_resource_list = sRSConfig->sRSResource_List;
    uint32_t srs_resource_list_length = srs_resource_list->srs_resource_list_length;
    asn1cCalloc(f1_sRSConfig->sRSResource_List, f1_sRSResource_List);
    for (int i = 0; i < srs_resource_list_length; i++) {
      asn1cSequenceAdd(f1_sRSResource_List->list, F1AP_SRSResource_t, f1_srs_resource);
      f1ap_srs_resource_t *srs_resource = &srs_resource_list->srs_resource[i];
      f1_srs_resource->sRSResourceID = srs_resource->sRSResourceID;
      switch (srs_resource->nrofSRS_Ports) {
        case F1AP_SRS_NUMBER_OF_PORTS_N1:
          f1_srs_resource->nrofSRS_Ports = F1AP_SRSResource__nrofSRS_Ports_port1;
          break;
        case F1AP_SRS_NUMBER_OF_PORTS_N2:
          f1_srs_resource->nrofSRS_Ports = F1AP_SRSResource__nrofSRS_Ports_ports2;
          break;
        case F1AP_SRS_NUMBER_OF_PORTS_N4:
          f1_srs_resource->nrofSRS_Ports = F1AP_SRSResource__nrofSRS_Ports_ports4;
          break;
        default:
          AssertFatal(false, "illegal number of srs ports %d\n", srs_resource->nrofSRS_Ports);
          break;
      }
      switch (srs_resource->transmissionComb.present) {
        case F1AP_TRANSMISSION_COMB_PR_NOTHING:
          f1_srs_resource->transmissionComb.present = F1AP_TransmissionComb_PR_NOTHING;
          break;
        case F1AP_TRANSMISSION_COMB_PR_N2:
          f1_srs_resource->transmissionComb.present = F1AP_TransmissionComb_PR_n2;
          asn1cCalloc(f1_srs_resource->transmissionComb.choice.n2, f1_n2);
          f1_n2->combOffset_n2 = srs_resource->transmissionComb.choice.n2.combOffset_n2;
          f1_n2->cyclicShift_n2 = srs_resource->transmissionComb.choice.n2.cyclicShift_n2;
          break;
        case F1AP_TRANSMISSION_COMB_PR_N4:
          f1_srs_resource->transmissionComb.present = F1AP_TransmissionComb_PR_n4;
          asn1cCalloc(f1_srs_resource->transmissionComb.choice.n4, f1_n4);
          f1_n4->combOffset_n4 = srs_resource->transmissionComb.choice.n4.combOffset_n4;
          f1_n4->cyclicShift_n4 = srs_resource->transmissionComb.choice.n4.cyclicShift_n4;
          break;
        default:
          AssertFatal(false, "illegal transmissionComb %d\n", srs_resource->transmissionComb.present);
          break;
      }

      f1_srs_resource->startPosition = srs_resource->startPosition;

      switch (srs_resource->nrofSymbols) {
        case F1AP_SRS_NUMBER_OF_SYMBOLS_N1:
          f1_srs_resource->nrofSymbols = F1AP_SRSResource__nrofSymbols_n1;
          break;
        case F1AP_SRS_NUMBER_OF_SYMBOLS_N2:
          f1_srs_resource->nrofSymbols = F1AP_SRSResource__nrofSymbols_n2;
          break;
        case F1AP_SRS_NUMBER_OF_SYMBOLS_N4:
          f1_srs_resource->nrofSymbols = F1AP_SRSResource__nrofSymbols_n4;
          break;
        default:
          AssertFatal(false, "illegal number of symbols %d\n", srs_resource->nrofSymbols);
          break;
      }

      switch (srs_resource->repetitionFactor) {
        case F1AP_SRS_REPETITION_FACTOR_RF1:
          f1_srs_resource->repetitionFactor = F1AP_SRSResource__repetitionFactor_n1;
          break;
        case F1AP_SRS_REPETITION_FACTOR_RF2:
          f1_srs_resource->repetitionFactor = F1AP_SRSResource__repetitionFactor_n2;
          break;
        case F1AP_SRS_REPETITION_FACTOR_RF4:
          f1_srs_resource->repetitionFactor = F1AP_SRSResource__repetitionFactor_n4;
          break;
        default:
          AssertFatal(false, "illegal repetition factor %d\n", srs_resource->repetitionFactor);
          break;
      }

      f1_srs_resource->freqDomainPosition = srs_resource->freqDomainPosition;
      f1_srs_resource->freqDomainShift = srs_resource->freqDomainShift;
      f1_srs_resource->c_SRS = srs_resource->c_SRS;
      f1_srs_resource->b_SRS = srs_resource->b_SRS;
      f1_srs_resource->b_hop = srs_resource->b_hop;

      switch (srs_resource->groupOrSequenceHopping) {
        case F1AP_GROUPORSEQUENCEHOPPING_NOTHING:
          f1_srs_resource->groupOrSequenceHopping = F1AP_SRSResource__groupOrSequenceHopping_neither;
          break;
        case F1AP_GROUPORSEQUENCEHOPPING_GROUPHOPPING:
          f1_srs_resource->groupOrSequenceHopping = F1AP_SRSResource__groupOrSequenceHopping_groupHopping;
          break;
        case F1AP_GROUPORSEQUENCEHOPPING_SEQUENCEHOPPING:
          f1_srs_resource->groupOrSequenceHopping = F1AP_SRSResource__groupOrSequenceHopping_sequenceHopping;
          break;
        default:
          AssertFatal(false, "illegal groupOrSequenceHopping %d\n", srs_resource->groupOrSequenceHopping);
          break;
      }

      if (srs_resource->resourceType.present == F1AP_RESOURCE_TYPE_PR_NOTHING) {
        f1_srs_resource->resourceType.present = F1AP_ResourceType_PR_NOTHING;
      } else if (srs_resource->resourceType.present == F1AP_RESOURCE_TYPE_PR_PERIODIC) {
        f1_srs_resource->resourceType.present = F1AP_ResourceType_PR_periodic;
        asn1cCalloc(f1_srs_resource->resourceType.choice.periodic, f1_periodic);
        switch (srs_resource->resourceType.choice.periodic.periodicity) {
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT1:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot1;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT2:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot2;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT4:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot4;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT5:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot5;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT8:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot8;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT10:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot10;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT16:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot16;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT20:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot20;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT32:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot32;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT40:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot40;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT64:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot64;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT80:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot80;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT160:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot160;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT320:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot320;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT640:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot640;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT1280:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot1280;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT2560:
            f1_periodic->periodicity = F1AP_ResourceTypePeriodic__periodicity_slot2560;
            break;
          default:
            AssertFatal(false, "illegal periodicity %d\n", srs_resource->resourceType.choice.periodic.periodicity);
            break;
        }
        f1_periodic->offset = srs_resource->resourceType.choice.periodic.offset;
      } else if (srs_resource->resourceType.present == F1AP_RESOURCE_TYPE_PR_SEMI_PERSISTENT) {
        f1_srs_resource->resourceType.present = F1AP_ResourceType_PR_semi_persistent;
        asn1cCalloc(f1_srs_resource->resourceType.choice.semi_persistent, f1_semi_persistent);
        switch (srs_resource->resourceType.choice.semi_persistent.periodicity) {
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT1:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot1;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT2:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot2;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT4:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot4;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT5:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot5;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT8:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot8;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT10:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot10;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT16:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot16;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT20:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot20;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT32:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot32;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT40:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot40;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT64:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot64;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT80:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot80;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT160:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot160;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT320:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot320;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT640:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot640;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT1280:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot1280;
            break;
          case F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT2560:
            f1_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistent__periodicity_slot2560;
            break;
          default:
            AssertFatal(false, "illegal periodicity %d\n", srs_resource->resourceType.choice.semi_persistent.periodicity);
            break;
        }
        f1_semi_persistent->offset = srs_resource->resourceType.choice.semi_persistent.offset;
      } else if (srs_resource->resourceType.present == F1AP_RESOURCE_TYPE_PR_APERIODIC) {
        f1_srs_resource->resourceType.present = F1AP_ResourceType_PR_aperiodic;
        asn1cCalloc(f1_srs_resource->resourceType.choice.aperiodic, f1_aperiodic);
        f1_aperiodic->aperiodicResourceType = srs_resource->resourceType.choice.aperiodic.aperiodicResourceType;
      } else {
        AssertFatal(false, "illegal resourceType %d\n", srs_resource->resourceType.present);
      }

      f1_srs_resource->sequenceId = srs_resource->sequenceId;
    }
  }

  // optional: posSRSResource_List
  if (sRSConfig->posSRSResource_List) {
    f1ap_pos_srs_resource_list_t *pos_srs_resource_list = sRSConfig->posSRSResource_List;
    uint32_t pos_srs_resource_list_length = pos_srs_resource_list->pos_srs_resource_list_length;
    asn1cCalloc(f1_sRSConfig->posSRSResource_List, f1_posSRSResource_List);
    for (int i = 0; i < pos_srs_resource_list_length; i++) {
      asn1cSequenceAdd(f1_posSRSResource_List->list, F1AP_PosSRSResource_Item_t, f1_pos_srs_resource);
      f1ap_pos_srs_resource_item_t *pos_srs_resource = &pos_srs_resource_list->pos_srs_resource_item[i];
      f1_pos_srs_resource->srs_PosResourceId = pos_srs_resource->srs_PosResourceId;

      switch (pos_srs_resource->transmissionCombPos.present) {
        case F1AP_TRANSMISSION_COMB_POS_PR_NOTHING:
          f1_pos_srs_resource->transmissionCombPos.present = F1AP_TransmissionCombPos_PR_NOTHING;
          break;
        case F1AP_TRANSMISSION_COMB_POS_PR_N2:
          f1_pos_srs_resource->transmissionCombPos.present = F1AP_TransmissionCombPos_PR_n2;
          asn1cCalloc(f1_pos_srs_resource->transmissionCombPos.choice.n2, f1_pos_srs_resource_n2);
          f1_pos_srs_resource_n2->combOffset_n2 = pos_srs_resource->transmissionCombPos.choice.n2.combOffset_n2;
          f1_pos_srs_resource_n2->cyclicShift_n2 = pos_srs_resource->transmissionCombPos.choice.n2.cyclicShift_n2;
          break;
        case F1AP_TRANSMISSION_COMB_POS_PR_N4:
          f1_pos_srs_resource->transmissionCombPos.present = F1AP_TransmissionCombPos_PR_n4;
          asn1cCalloc(f1_pos_srs_resource->transmissionCombPos.choice.n4, f1_pos_srs_resource_n4);
          f1_pos_srs_resource_n4->combOffset_n4 = pos_srs_resource->transmissionCombPos.choice.n4.combOffset_n4;
          f1_pos_srs_resource_n4->cyclicShift_n4 = pos_srs_resource->transmissionCombPos.choice.n4.cyclicShift_n4;
          break;
        case F1AP_TRANSMISSION_COMB_POS_PR_N8:
          f1_pos_srs_resource->transmissionCombPos.present = F1AP_TransmissionCombPos_PR_n8;
          asn1cCalloc(f1_pos_srs_resource->transmissionCombPos.choice.n8, f1_pos_srs_resource_n8);
          f1_pos_srs_resource_n8->combOffset_n8 = pos_srs_resource->transmissionCombPos.choice.n8.combOffset_n8;
          f1_pos_srs_resource_n8->cyclicShift_n8 = pos_srs_resource->transmissionCombPos.choice.n8.cyclicShift_n8;
          break;
        default:
          AssertFatal(false, "illegal transmissionComb %d\n", pos_srs_resource->transmissionCombPos.present);
          break;
      }

      f1_pos_srs_resource->startPosition = pos_srs_resource->startPosition;

      switch (pos_srs_resource->nrofSymbols) {
        case F1AP_SRS_RESOURCE_ITEM_NUMBER_OF_SYMBOLS_N1:
          f1_pos_srs_resource->nrofSymbols = F1AP_PosSRSResource_Item__nrofSymbols_n1;
          break;
        case F1AP_SRS_RESOURCE_ITEM_NUMBER_OF_SYMBOLS_N2:
          f1_pos_srs_resource->nrofSymbols = F1AP_PosSRSResource_Item__nrofSymbols_n2;
          break;
        case F1AP_SRS_RESOURCE_ITEM_NUMBER_OF_SYMBOLS_N4:
          f1_pos_srs_resource->nrofSymbols = F1AP_PosSRSResource_Item__nrofSymbols_n4;
          break;
        case F1AP_SRS_RESOURCE_ITEM_NUMBER_OF_SYMBOLS_N8:
          f1_pos_srs_resource->nrofSymbols = F1AP_PosSRSResource_Item__nrofSymbols_n8;
          break;
        case F1AP_SRS_RESOURCE_ITEM_NUMBER_OF_SYMBOLS_N12:
          f1_pos_srs_resource->nrofSymbols = F1AP_PosSRSResource_Item__nrofSymbols_n12;
          break;
        default:
          AssertFatal(false, "illegal number of symbols %d\n", pos_srs_resource->nrofSymbols);
          break;
      }

      f1_pos_srs_resource->freqDomainShift = pos_srs_resource->freqDomainShift;
      f1_pos_srs_resource->c_SRS = pos_srs_resource->c_SRS;

      switch (pos_srs_resource->groupOrSequenceHopping) {
        case F1AP_GROUPORSEQUENCEHOPPING_NOTHING:
          f1_pos_srs_resource->groupOrSequenceHopping = F1AP_PosSRSResource_Item__groupOrSequenceHopping_neither;
          break;
        case F1AP_GROUPORSEQUENCEHOPPING_GROUPHOPPING:
          f1_pos_srs_resource->groupOrSequenceHopping = F1AP_PosSRSResource_Item__groupOrSequenceHopping_groupHopping;
          break;
        case F1AP_GROUPORSEQUENCEHOPPING_SEQUENCEHOPPING:
          f1_pos_srs_resource->groupOrSequenceHopping = F1AP_PosSRSResource_Item__groupOrSequenceHopping_sequenceHopping;
          break;
        default:
          AssertFatal(false, "illegal groupOrSequenceHopping %d\n", pos_srs_resource->groupOrSequenceHopping);
          break;
      }

      if (pos_srs_resource->resourceTypePos.present == F1AP_RESOURCE_TYPE_POS_PR_NOTHING) {
        f1_pos_srs_resource->resourceTypePos.present = F1AP_ResourceTypePos_PR_NOTHING;
      } else if (pos_srs_resource->resourceTypePos.present == F1AP_RESOURCE_TYPE_POS_PR_PERIODIC) {
        f1_pos_srs_resource->resourceTypePos.present = F1AP_ResourceTypePos_PR_periodic;
        asn1cCalloc(f1_pos_srs_resource->resourceTypePos.choice.periodic, f1_pos_periodic);
        switch (pos_srs_resource->resourceTypePos.choice.periodic.periodicity) {
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT1:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot1;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT2:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot2;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT4:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot4;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT5:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot5;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT8:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot8;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT10:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot10;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT16:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot16;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT20:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot20;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT32:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot32;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT40:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot40;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT64:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot64;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT80:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot80;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT160:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot160;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT320:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot320;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT640:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot640;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT1280:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot1280;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT2560:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot2560;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT5120:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot5120;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT10240:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot10240;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT20480:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot20480;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT40960:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot40960;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT81920:
            f1_pos_periodic->periodicity = F1AP_ResourceTypePeriodicPos__periodicity_slot81920;
            break;
          default:
            AssertFatal(false, "illegal periodicity %d\n", pos_srs_resource->resourceTypePos.choice.periodic.periodicity);
            break;
        }

        f1_pos_periodic->offset = pos_srs_resource->resourceTypePos.choice.periodic.offset;
      } else if (pos_srs_resource->resourceTypePos.present == F1AP_RESOURCE_TYPE_POS_PR_SEMI_PERSISTENT) {
        f1_pos_srs_resource->resourceTypePos.present = F1AP_ResourceTypePos_PR_semi_persistent;
        asn1cCalloc(f1_pos_srs_resource->resourceTypePos.choice.semi_persistent, f1_pos_semi_persistent);
        switch (pos_srs_resource->resourceTypePos.choice.semi_persistent.periodicity) {
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT1:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot1;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT2:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot2;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT4:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot4;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT5:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot5;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT8:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot8;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT10:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot10;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT16:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot16;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT20:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot20;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT32:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot32;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT40:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot40;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT64:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot64;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT80:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot80;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT160:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot160;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT320:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot320;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT640:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot640;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT1280:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot1280;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT2560:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot2560;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT5120:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot5120;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT10240:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot10240;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT20480:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot20480;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT40960:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot40960;
            break;
          case F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT81920:
            f1_pos_semi_persistent->periodicity = F1AP_ResourceTypeSemi_persistentPos__periodicity_slot81920;
            break;
          default:
            AssertFatal(false, "illegal periodicity %d\n", pos_srs_resource->resourceTypePos.choice.semi_persistent.periodicity);
            break;
        }
        f1_pos_semi_persistent->offset = pos_srs_resource->resourceTypePos.choice.semi_persistent.offset;
      } else if (pos_srs_resource->resourceTypePos.present == F1AP_RESOURCE_TYPE_POS_PR_APERIODIC) {
        f1_pos_srs_resource->resourceTypePos.present = F1AP_ResourceTypePos_PR_aperiodic;
        asn1cCalloc(f1_pos_srs_resource->resourceTypePos.choice.aperiodic, f1_pos_aperiodic);
        f1_pos_aperiodic->slotOffset = pos_srs_resource->resourceTypePos.choice.aperiodic.slotOffset;
      } else {
        AssertFatal(false, "illegal resourceType %d\n", pos_srs_resource->resourceTypePos.present);
      }

      f1_pos_srs_resource->sequenceId = pos_srs_resource->sequenceId;
    }
  }

  // optional: sRSResourceSet_List
  if (sRSConfig->sRSResourceSet_List) {
    f1ap_srs_resource_set_list_t *srs_resource_set_list = sRSConfig->sRSResourceSet_List;
    uint32_t srs_resource_set_list_length = srs_resource_set_list->srs_resource_set_list_length;
    asn1cCalloc(f1_sRSConfig->sRSResourceSet_List, f1_sRSResourceSet_List);
    for (int i = 0; i < srs_resource_set_list_length; i++) {
      asn1cSequenceAdd(f1_sRSResourceSet_List->list, F1AP_SRSResourceSet_t, f1_srs_resource_set);
      f1ap_srs_resource_set_t *srs_resource_set = &srs_resource_set_list->srs_resource_set[i];
      f1_srs_resource_set->sRSResourceSetID = srs_resource_set->sRSResourceSetID;
      uint8_t srs_resource_id_list_length = srs_resource_set->sRSResourceID_List.srs_resource_id_list_length;
      for (int j = 0; j < srs_resource_id_list_length; j++) {
        asn1cSequenceAdd(f1_srs_resource_set->sRSResourceID_List.list, F1AP_SRSResourceID_t, f1_srs_resource_id);
        *f1_srs_resource_id = srs_resource_set->sRSResourceID_List.srs_resource_id[j];
      }

      switch (srs_resource_set->resourceSetType.present) {
        case F1AP_RESOURCE_SET_TYPE_PR_NOTHING:
          f1_srs_resource_set->resourceSetType.present = F1AP_ResourceSetType_PR_NOTHING;
          break;
        case F1AP_RESOURCE_SET_TYPE_PR_PERIODIC:
          f1_srs_resource_set->resourceSetType.present = F1AP_ResourceSetType_PR_periodic;
          asn1cCalloc(f1_srs_resource_set->resourceSetType.choice.periodic, f1_periodic_set_type);
          f1_periodic_set_type->periodicSet = srs_resource_set->resourceSetType.choice.periodic.periodicSet;
          break;
        case F1AP_RESOURCE_SET_TYPE_PR_SEMI_PERSISTENT:
          f1_srs_resource_set->resourceSetType.present = F1AP_ResourceSetType_PR_semi_persistent;
          asn1cCalloc(f1_srs_resource_set->resourceSetType.choice.semi_persistent, f1_semi_persistent_set_type);
          f1_semi_persistent_set_type->semi_persistentSet =
              srs_resource_set->resourceSetType.choice.semi_persistent.semi_persistentSet;
          break;
        case F1AP_RESOURCE_SET_TYPE_PR_APERIODIC:
          f1_srs_resource_set->resourceSetType.present = F1AP_ResourceSetType_PR_aperiodic;
          asn1cCalloc(f1_srs_resource_set->resourceSetType.choice.aperiodic, f1_aperiodic_set_type);
          f1_aperiodic_set_type->sRSResourceTrigger_List = srs_resource_set->resourceSetType.choice.aperiodic.sRSResourceTrigger;
          f1_aperiodic_set_type->slotoffset = srs_resource_set->resourceSetType.choice.aperiodic.slotoffset;
          break;
        default:
          AssertFatal(false, "illegal resource set type %d\n", srs_resource_set->resourceSetType.present);
          break;
      }
    }
  }

  // optional: posSRSResourceSet_List
  if (sRSConfig->posSRSResourceSet_List) {
    f1ap_pos_srs_resource_set_list_t *pos_srs_resource_set_list = sRSConfig->posSRSResourceSet_List;
    uint32_t pos_srs_resource_set_list_length = pos_srs_resource_set_list->pos_srs_resource_set_list_length;
    asn1cCalloc(f1_sRSConfig->posSRSResourceSet_List, f1_posSRSResourceSet_List);
    for (int i = 0; i < pos_srs_resource_set_list_length; i++) {
      asn1cSequenceAdd(f1_posSRSResourceSet_List->list, F1AP_PosSRSResourceSet_Item_t, f1_pos_srs_resource_set);
      f1ap_pos_srs_resource_set_item_t *pos_srs_resource_set = &pos_srs_resource_set_list->pos_srs_resource_set_item[i];
      f1_pos_srs_resource_set->possrsResourceSetID = pos_srs_resource_set->possrsResourceSetID;
      uint8_t pos_srs_resource_id_list_length = pos_srs_resource_set->possRSResourceID_List.pos_srs_resource_id_list_length;
      for (int j = 0; j < pos_srs_resource_id_list_length; j++) {
        asn1cSequenceAdd(f1_pos_srs_resource_set->possRSResourceID_List.list, F1AP_SRSPosResourceID_t, f1_pos_srs_resource_id);
        *f1_pos_srs_resource_id = pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id[j];
      }

      switch (pos_srs_resource_set->posresourceSetType.present) {
        case F1AP_POS_RESOURCE_SET_TYPE_PR_NOTHING:
          f1_pos_srs_resource_set->posresourceSetType.present = F1AP_PosResourceSetType_PR_NOTHING;
          break;
        case F1AP_POS_RESOURCE_SET_TYPE_PR_PERIODIC:
          f1_pos_srs_resource_set->posresourceSetType.present = F1AP_PosResourceSetType_PR_periodic;
          asn1cCalloc(f1_pos_srs_resource_set->posresourceSetType.choice.periodic, f1_pos_periodic_set_type);
          f1_pos_periodic_set_type->posperiodicSet = pos_srs_resource_set->posresourceSetType.choice.periodic.posperiodicSet;
          break;
        case F1AP_POS_RESOURCE_SET_TYPE_PR_SEMI_PERSISTENT:
          f1_pos_srs_resource_set->posresourceSetType.present = F1AP_PosResourceSetType_PR_semi_persistent;
          asn1cCalloc(f1_pos_srs_resource_set->posresourceSetType.choice.semi_persistent, f1_pos_semi_persistent_set_type);
          f1_pos_semi_persistent_set_type->possemi_persistentSet =
              pos_srs_resource_set->posresourceSetType.choice.semi_persistent.possemi_persistentSet;
          break;
        case F1AP_POS_RESOURCE_SET_TYPE_PR_APERIODIC:
          f1_pos_srs_resource_set->posresourceSetType.present = F1AP_PosResourceSetType_PR_aperiodic;
          asn1cCalloc(f1_pos_srs_resource_set->posresourceSetType.choice.aperiodic, f1_pos_aperiodic_set_type);
          f1_pos_aperiodic_set_type->sRSResourceTrigger_List =
              pos_srs_resource_set->posresourceSetType.choice.aperiodic.sRSResourceTrigger_List;
          break;
        default:
          AssertFatal(false, "illegal resource set type pos %d\n", pos_srs_resource_set->posresourceSetType.present);
          break;
      }
    }
  }
}

static void encode_srs_carrier_list(F1AP_SRSCarrier_List_Item_t *f1_srs_carrier_list_item,
                                    f1ap_srs_carrier_list_item_t *srs_carrier_list_item)
{
  // pointA
  f1_srs_carrier_list_item->pointA = srs_carrier_list_item->pointA;

  // Uplink Channel BW-PerSCS-List
  f1ap_uplink_channel_bw_per_scs_list_t *uplink_channel_bw_per_scs_list = &srs_carrier_list_item->uplink_channel_bw_per_scs_list;
  F1AP_UplinkChannelBW_PerSCS_List_t *f1_uplink_channel_bw_per_scs_list = &f1_srs_carrier_list_item->uplinkChannelBW_PerSCS_List;

  uint32_t scs_specific_carrier_list_length = uplink_channel_bw_per_scs_list->scs_specific_carrier_list_length;
  for (int i = 0; i < scs_specific_carrier_list_length; i++) {
    asn1cSequenceAdd(f1_uplink_channel_bw_per_scs_list->list, F1AP_SCS_SpecificCarrier_t, f1_scs_specific_carrier);
    f1ap_scs_specific_carrier_t *scs_specific_carrier = &uplink_channel_bw_per_scs_list->scs_specific_carrier[i];
    // offset to carrier
    f1_scs_specific_carrier->offsetToCarrier = scs_specific_carrier->offsetToCarrier;
    // subcarrier spacing
    switch (scs_specific_carrier->subcarrierSpacing) {
      case F1AP_SUBCARRIER_SPACING_15KHZ:
        f1_scs_specific_carrier->subcarrierSpacing = F1AP_SCS_SpecificCarrier__subcarrierSpacing_kHz15;
        break;
      case F1AP_SUBCARRIER_SPACING_30KHZ:
        f1_scs_specific_carrier->subcarrierSpacing = F1AP_SCS_SpecificCarrier__subcarrierSpacing_kHz30;
        break;
      case F1AP_SUBCARRIER_SPACING_60KHZ:
        f1_scs_specific_carrier->subcarrierSpacing = F1AP_SCS_SpecificCarrier__subcarrierSpacing_kHz60;
        break;
      case F1AP_SUBCARRIER_SPACING_120KHZ:
        f1_scs_specific_carrier->subcarrierSpacing = F1AP_SCS_SpecificCarrier__subcarrierSpacing_kHz120;
        break;
      default:
        AssertFatal(false, "illegal subcarrier spacing %d\n", scs_specific_carrier->subcarrierSpacing);
        break;
    }
    // carrier bandwidth
    f1_scs_specific_carrier->carrierBandwidth = scs_specific_carrier->carrierBandwidth;
  }

  // Active UL BWP
  F1AP_ActiveULBWP_t *f1_active_ul_bwp = &f1_srs_carrier_list_item->activeULBWP;
  f1ap_active_ul_bwp_t *active_ul_bwp = &srs_carrier_list_item->active_ul_bwp;

  // location and bandwidth
  f1_active_ul_bwp->locationAndBandwidth = active_ul_bwp->locationAndBandwidth;
  // subcarrier spacing
  switch (active_ul_bwp->subcarrierSpacing) {
    case F1AP_SUBCARRIER_SPACING_15KHZ:
      f1_active_ul_bwp->subcarrierSpacing = F1AP_ActiveULBWP__subcarrierSpacing_kHz15;
      break;
    case F1AP_SUBCARRIER_SPACING_30KHZ:
      f1_active_ul_bwp->subcarrierSpacing = F1AP_ActiveULBWP__subcarrierSpacing_kHz30;
      break;
    case F1AP_SUBCARRIER_SPACING_60KHZ:
      f1_active_ul_bwp->subcarrierSpacing = F1AP_ActiveULBWP__subcarrierSpacing_kHz60;
      break;
    case F1AP_SUBCARRIER_SPACING_120KHZ:
      f1_active_ul_bwp->subcarrierSpacing = F1AP_ActiveULBWP__subcarrierSpacing_kHz120;
      break;
    default:
      AssertFatal(false, "illegal subcarrier spacing %d\n", active_ul_bwp->subcarrierSpacing);
      break;
  }

  // cyclic prefix
  if (active_ul_bwp->cyclicPrefix == F1AP_CP_TYPE_NORMAL)
    f1_active_ul_bwp->cyclicPrefix = F1AP_ActiveULBWP__cyclicPrefix_normal;
  else
    f1_active_ul_bwp->cyclicPrefix = F1AP_ActiveULBWP__cyclicPrefix_extended;

  // Tx Direct Current Location
  f1_active_ul_bwp->txDirectCurrentLocation = active_ul_bwp->txDirectCurrentLocation;

  // SRS Config
  F1AP_SRSConfig_t *f1_sRSConfig = &f1_active_ul_bwp->sRSConfig;
  f1ap_srs_config_t *sRSConfig = &active_ul_bwp->sRSConfig;
  encode_srs_config(f1_sRSConfig, sRSConfig);
}

static void decode_srs_config(F1AP_SRSConfig_t *f1_sRSConfig, f1ap_srs_config_t *sRSConfig)
{
  // optional: sRSResource_List
  if (f1_sRSConfig->sRSResource_List) {
    sRSConfig->sRSResource_List = calloc_or_fail(1, sizeof(*sRSConfig->sRSResource_List));
    f1ap_srs_resource_list_t *srs_resource_list = sRSConfig->sRSResource_List;
    uint32_t srs_resource_list_length = f1_sRSConfig->sRSResource_List->list.count;
    srs_resource_list->srs_resource_list_length = srs_resource_list_length;
    srs_resource_list->srs_resource = calloc_or_fail(srs_resource_list_length, sizeof(*srs_resource_list->srs_resource));
    for (int i = 0; i < srs_resource_list_length; i++) {
      f1ap_srs_resource_t *srs_resource = &srs_resource_list->srs_resource[i];
      F1AP_SRSResource_t *f1_srs_resource = f1_sRSConfig->sRSResource_List->list.array[i];
      srs_resource->sRSResourceID = f1_srs_resource->sRSResourceID;
      switch (f1_srs_resource->nrofSRS_Ports) {
        case F1AP_SRSResource__nrofSRS_Ports_port1:
          srs_resource->nrofSRS_Ports = F1AP_SRS_NUMBER_OF_PORTS_N1;
          break;
        case F1AP_SRSResource__nrofSRS_Ports_ports2:
          srs_resource->nrofSRS_Ports = F1AP_SRS_NUMBER_OF_PORTS_N2;
          break;
        case F1AP_SRSResource__nrofSRS_Ports_ports4:
          srs_resource->nrofSRS_Ports = F1AP_SRS_NUMBER_OF_PORTS_N4;
          break;
        default:
          AssertFatal(false, "illegal number of srs ports %ld\n", f1_srs_resource->nrofSRS_Ports);
          break;
      }

      switch (f1_srs_resource->transmissionComb.present) {
        case F1AP_TransmissionComb_PR_NOTHING:
          srs_resource->transmissionComb.present = F1AP_TRANSMISSION_COMB_PR_NOTHING;
          break;
        case F1AP_TransmissionComb_PR_n2:
          srs_resource->transmissionComb.present = F1AP_TRANSMISSION_COMB_PR_N2;
          srs_resource->transmissionComb.choice.n2.combOffset_n2 = f1_srs_resource->transmissionComb.choice.n2->combOffset_n2;
          srs_resource->transmissionComb.choice.n2.cyclicShift_n2 = f1_srs_resource->transmissionComb.choice.n2->cyclicShift_n2;
          break;
        case F1AP_TransmissionComb_PR_n4:
          srs_resource->transmissionComb.present = F1AP_TRANSMISSION_COMB_PR_N4;
          srs_resource->transmissionComb.choice.n4.combOffset_n4 = f1_srs_resource->transmissionComb.choice.n4->combOffset_n4;
          srs_resource->transmissionComb.choice.n4.cyclicShift_n4 = f1_srs_resource->transmissionComb.choice.n4->cyclicShift_n4;
          break;
        default:
          AssertFatal(false, "illegal transmissionComb %d\n", f1_srs_resource->transmissionComb.present);
          break;
      }

      srs_resource->startPosition = f1_srs_resource->startPosition;

      switch (f1_srs_resource->nrofSymbols) {
        case F1AP_SRSResource__nrofSymbols_n1:
          srs_resource->nrofSymbols = F1AP_SRS_NUMBER_OF_SYMBOLS_N1;
          break;
        case F1AP_SRSResource__nrofSymbols_n2:
          srs_resource->nrofSymbols = F1AP_SRS_NUMBER_OF_SYMBOLS_N2;
          break;
        case F1AP_SRSResource__nrofSymbols_n4:
          srs_resource->nrofSymbols = F1AP_SRS_NUMBER_OF_SYMBOLS_N4;
          break;
        default:
          AssertFatal(false, "illegal number of symbols %ld\n", f1_srs_resource->nrofSymbols);
          break;
      }

      switch (f1_srs_resource->repetitionFactor) {
        case F1AP_SRSResource__repetitionFactor_n1:
          srs_resource->repetitionFactor = F1AP_SRS_REPETITION_FACTOR_RF1;
          break;
        case F1AP_SRSResource__repetitionFactor_n2:
          srs_resource->repetitionFactor = F1AP_SRS_REPETITION_FACTOR_RF2;
          break;
        case F1AP_SRSResource__repetitionFactor_n4:
          srs_resource->repetitionFactor = F1AP_SRS_REPETITION_FACTOR_RF4;
          break;
        default:
          AssertFatal(false, "illegal repetition factor %ld\n", f1_srs_resource->repetitionFactor);
          break;
      }

      srs_resource->freqDomainPosition = f1_srs_resource->freqDomainPosition;
      srs_resource->freqDomainShift = f1_srs_resource->freqDomainShift;
      srs_resource->c_SRS = f1_srs_resource->c_SRS;
      srs_resource->b_SRS = f1_srs_resource->b_SRS;
      srs_resource->b_hop = f1_srs_resource->b_hop;

      switch (f1_srs_resource->groupOrSequenceHopping) {
        case F1AP_SRSResource__groupOrSequenceHopping_neither:
          srs_resource->groupOrSequenceHopping = F1AP_GROUPORSEQUENCEHOPPING_NOTHING;
          break;
        case F1AP_SRSResource__groupOrSequenceHopping_groupHopping:
          srs_resource->groupOrSequenceHopping = F1AP_GROUPORSEQUENCEHOPPING_GROUPHOPPING;
          break;
        case F1AP_SRSResource__groupOrSequenceHopping_sequenceHopping:
          srs_resource->groupOrSequenceHopping = F1AP_GROUPORSEQUENCEHOPPING_SEQUENCEHOPPING;
          break;
        default:
          AssertFatal(false, "illegal groupOrSequenceHopping %ld\n", f1_srs_resource->groupOrSequenceHopping);
          break;
      }

      if (f1_srs_resource->resourceType.present == F1AP_ResourceType_PR_NOTHING) {
        srs_resource->resourceType.present = F1AP_RESOURCE_TYPE_PR_NOTHING;
      } else if (f1_srs_resource->resourceType.present == F1AP_ResourceType_PR_periodic) {
        srs_resource->resourceType.present = F1AP_RESOURCE_TYPE_PR_PERIODIC;
        f1ap_resource_type_periodic_t *periodic = &srs_resource->resourceType.choice.periodic;
        switch (f1_srs_resource->resourceType.choice.periodic->periodicity) {
          case F1AP_ResourceTypePeriodic__periodicity_slot1:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT1;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot2:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT2;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot4:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT4;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot5:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT5;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot8:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT8;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot10:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT10;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot16:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT16;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot20:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT20;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot32:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT32;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot40:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT40;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot64:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT64;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot80:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT80;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot160:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT160;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot320:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT320;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot640:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT640;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot1280:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT1280;
            break;
          case F1AP_ResourceTypePeriodic__periodicity_slot2560:
            periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT2560;
            break;
          default:
            AssertFatal(false, "illegal periodicity %ld\n", f1_srs_resource->resourceType.choice.periodic->periodicity);
            break;
        }
        periodic->offset = f1_srs_resource->resourceType.choice.periodic->offset;
      } else if (f1_srs_resource->resourceType.present == F1AP_ResourceType_PR_semi_persistent) {
        srs_resource->resourceType.present = F1AP_RESOURCE_TYPE_PR_SEMI_PERSISTENT;
        f1ap_resource_type_semi_persistent_t *semi_persistent = &srs_resource->resourceType.choice.semi_persistent;
        switch (f1_srs_resource->resourceType.choice.semi_persistent->periodicity) {
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot1:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT1;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot2:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT2;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot4:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT4;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot5:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT5;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot8:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT8;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot10:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT10;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot16:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT16;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot20:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT20;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot32:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT32;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot40:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT40;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot64:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT64;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot80:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT80;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot160:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT160;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot320:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT320;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot640:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT640;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot1280:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT1280;
            break;
          case F1AP_ResourceTypeSemi_persistent__periodicity_slot2560:
            semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_PERIODICITY_SLOT2560;
            break;
          default:
            AssertFatal(false, "illegal periodicity %ld\n", f1_srs_resource->resourceType.choice.semi_persistent->periodicity);
            break;
        }
        semi_persistent->offset = f1_srs_resource->resourceType.choice.semi_persistent->offset;
      } else if (f1_srs_resource->resourceType.present == F1AP_ResourceType_PR_aperiodic) {
        srs_resource->resourceType.present = F1AP_RESOURCE_TYPE_PR_APERIODIC;
        srs_resource->resourceType.choice.aperiodic.aperiodicResourceType =
            f1_srs_resource->resourceType.choice.aperiodic->aperiodicResourceType;
      } else {
        AssertFatal(false, "illegal resourceType %d\n", f1_srs_resource->resourceType.present);
      }

      srs_resource->sequenceId = f1_srs_resource->sequenceId;
    }
  }

  // optional: posSRSResource_List
  if (f1_sRSConfig->posSRSResource_List) {
    sRSConfig->posSRSResource_List = calloc_or_fail(1, sizeof(*sRSConfig->posSRSResource_List));
    f1ap_pos_srs_resource_list_t *pos_srs_resource_list = sRSConfig->posSRSResource_List;
    uint32_t pos_srs_resource_list_length = f1_sRSConfig->posSRSResource_List->list.count;
    pos_srs_resource_list->pos_srs_resource_list_length = pos_srs_resource_list_length;
    pos_srs_resource_list->pos_srs_resource_item =
        calloc_or_fail(pos_srs_resource_list_length, sizeof(*pos_srs_resource_list->pos_srs_resource_item));
    for (int i = 0; i < pos_srs_resource_list_length; i++) {
      F1AP_PosSRSResource_Item_t *f1_pos_srs_resource = f1_sRSConfig->posSRSResource_List->list.array[i];
      f1ap_pos_srs_resource_item_t *pos_srs_resource = &pos_srs_resource_list->pos_srs_resource_item[i];
      pos_srs_resource->srs_PosResourceId = f1_pos_srs_resource->srs_PosResourceId;

      switch (f1_pos_srs_resource->transmissionCombPos.present) {
        case F1AP_TransmissionCombPos_PR_NOTHING:
          pos_srs_resource->transmissionCombPos.present = F1AP_TRANSMISSION_COMB_POS_PR_NOTHING;
          break;
        case F1AP_TransmissionCombPos_PR_n2:
          pos_srs_resource->transmissionCombPos.present = F1AP_TRANSMISSION_COMB_POS_PR_N2;
          pos_srs_resource->transmissionCombPos.choice.n2.combOffset_n2 =
              f1_pos_srs_resource->transmissionCombPos.choice.n2->combOffset_n2;
          pos_srs_resource->transmissionCombPos.choice.n2.cyclicShift_n2 =
              f1_pos_srs_resource->transmissionCombPos.choice.n2->cyclicShift_n2;
          break;
        case F1AP_TransmissionCombPos_PR_n4:
          pos_srs_resource->transmissionCombPos.present = F1AP_TRANSMISSION_COMB_POS_PR_N4;
          pos_srs_resource->transmissionCombPos.choice.n4.combOffset_n4 =
              f1_pos_srs_resource->transmissionCombPos.choice.n4->combOffset_n4;
          pos_srs_resource->transmissionCombPos.choice.n4.cyclicShift_n4 =
              f1_pos_srs_resource->transmissionCombPos.choice.n4->cyclicShift_n4;
          break;
        case F1AP_TransmissionCombPos_PR_n8:
          pos_srs_resource->transmissionCombPos.present = F1AP_TRANSMISSION_COMB_POS_PR_N8;
          pos_srs_resource->transmissionCombPos.choice.n8.combOffset_n8 =
              f1_pos_srs_resource->transmissionCombPos.choice.n8->combOffset_n8;
          pos_srs_resource->transmissionCombPos.choice.n8.cyclicShift_n8 =
              f1_pos_srs_resource->transmissionCombPos.choice.n8->cyclicShift_n8;
          break;
        default:
          AssertFatal(false, "illegal transmissionComb %d\n", f1_pos_srs_resource->transmissionCombPos.present);
          break;
      }

      pos_srs_resource->startPosition = f1_pos_srs_resource->startPosition;

      switch (f1_pos_srs_resource->nrofSymbols) {
        case F1AP_PosSRSResource_Item__nrofSymbols_n1:
          pos_srs_resource->nrofSymbols = F1AP_SRS_RESOURCE_ITEM_NUMBER_OF_SYMBOLS_N1;
          break;
        case F1AP_PosSRSResource_Item__nrofSymbols_n2:
          pos_srs_resource->nrofSymbols = F1AP_SRS_RESOURCE_ITEM_NUMBER_OF_SYMBOLS_N2;
          break;
        case F1AP_PosSRSResource_Item__nrofSymbols_n4:
          pos_srs_resource->nrofSymbols = F1AP_SRS_RESOURCE_ITEM_NUMBER_OF_SYMBOLS_N4;
          break;
        case F1AP_PosSRSResource_Item__nrofSymbols_n8:
          pos_srs_resource->nrofSymbols = F1AP_SRS_RESOURCE_ITEM_NUMBER_OF_SYMBOLS_N8;
          break;
        case F1AP_PosSRSResource_Item__nrofSymbols_n12:
          pos_srs_resource->nrofSymbols = F1AP_SRS_RESOURCE_ITEM_NUMBER_OF_SYMBOLS_N12;
          break;
        default:
          AssertFatal(false, "illegal number of symbols %ld\n", f1_pos_srs_resource->nrofSymbols);
          break;
      }

      pos_srs_resource->freqDomainShift = f1_pos_srs_resource->freqDomainShift;
      pos_srs_resource->c_SRS = f1_pos_srs_resource->c_SRS;

      switch (f1_pos_srs_resource->groupOrSequenceHopping) {
        case F1AP_PosSRSResource_Item__groupOrSequenceHopping_neither:
          pos_srs_resource->groupOrSequenceHopping = F1AP_GROUPORSEQUENCEHOPPING_NOTHING;
          break;
        case F1AP_PosSRSResource_Item__groupOrSequenceHopping_groupHopping:
          pos_srs_resource->groupOrSequenceHopping = F1AP_GROUPORSEQUENCEHOPPING_GROUPHOPPING;
          break;
        case F1AP_PosSRSResource_Item__groupOrSequenceHopping_sequenceHopping:
          pos_srs_resource->groupOrSequenceHopping = F1AP_GROUPORSEQUENCEHOPPING_SEQUENCEHOPPING;
          break;
        default:
          AssertFatal(false, "illegal groupOrSequenceHopping %ld\n", f1_pos_srs_resource->groupOrSequenceHopping);
          break;
      }

      if (f1_pos_srs_resource->resourceTypePos.present == F1AP_ResourceTypePos_PR_NOTHING) {
        pos_srs_resource->resourceTypePos.present = F1AP_RESOURCE_TYPE_POS_PR_NOTHING;
      } else if (f1_pos_srs_resource->resourceTypePos.present == F1AP_ResourceTypePos_PR_periodic) {
        pos_srs_resource->resourceTypePos.present = F1AP_RESOURCE_TYPE_POS_PR_PERIODIC;
        f1ap_resource_type_periodic_pos_t *pos_periodic = &pos_srs_resource->resourceTypePos.choice.periodic;
        switch (f1_pos_srs_resource->resourceTypePos.choice.periodic->periodicity) {
          case F1AP_ResourceTypePeriodicPos__periodicity_slot1:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT1;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot2:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT2;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot4:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT4;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot5:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT5;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot8:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT8;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot10:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT10;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot16:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT16;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot20:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT20;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot32:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT32;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot40:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT40;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot64:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT64;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot80:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT80;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot160:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT160;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot320:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT320;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot640:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT640;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot1280:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT1280;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot2560:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT2560;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot5120:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT5120;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot10240:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT10240;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot20480:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT20480;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot40960:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT40960;
            break;
          case F1AP_ResourceTypePeriodicPos__periodicity_slot81920:
            pos_periodic->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT81920;
            break;
          default:
            AssertFatal(false, "illegal periodicity %ld\n", f1_pos_srs_resource->resourceTypePos.choice.periodic->periodicity);
            break;
        }
        pos_periodic->offset = f1_pos_srs_resource->resourceTypePos.choice.periodic->offset;
      } else if (f1_pos_srs_resource->resourceTypePos.present == F1AP_ResourceTypePos_PR_semi_persistent) {
        pos_srs_resource->resourceTypePos.present = F1AP_RESOURCE_TYPE_POS_PR_SEMI_PERSISTENT;
        f1ap_resource_type_semi_persistent_pos_t *pos_semi_persistent = &pos_srs_resource->resourceTypePos.choice.semi_persistent;
        switch (f1_pos_srs_resource->resourceTypePos.choice.semi_persistent->periodicity) {
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot1:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT1;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot2:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT2;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot4:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT4;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot5:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT5;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot8:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT8;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot10:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT10;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot16:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT16;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot20:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT20;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot32:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT32;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot40:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT40;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot64:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT64;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot80:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT80;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot160:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT160;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot320:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT320;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot640:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT640;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot1280:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT1280;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot2560:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT2560;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot5120:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT5120;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot10240:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT10240;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot20480:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT20480;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot40960:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT40960;
            break;
          case F1AP_ResourceTypeSemi_persistentPos__periodicity_slot81920:
            pos_semi_persistent->periodicity = F1AP_SRS_RESOURCE_TYPE_POS_PERIODICITY_SLOT81920;
            break;
          default:
            AssertFatal(false,
                        "illegal periodicity %ld\n",
                        f1_pos_srs_resource->resourceTypePos.choice.semi_persistent->periodicity);
            break;
        }
        pos_semi_persistent->offset = f1_pos_srs_resource->resourceTypePos.choice.semi_persistent->offset;
      } else if (f1_pos_srs_resource->resourceTypePos.present == F1AP_ResourceTypePos_PR_aperiodic) {
        pos_srs_resource->resourceTypePos.present = F1AP_RESOURCE_TYPE_POS_PR_APERIODIC;
        pos_srs_resource->resourceTypePos.choice.aperiodic.slotOffset =
            f1_pos_srs_resource->resourceTypePos.choice.aperiodic->slotOffset;
      } else {
        AssertFatal(false, "illegal resourceType %d\n", f1_pos_srs_resource->resourceTypePos.present);
      }

      pos_srs_resource->sequenceId = f1_pos_srs_resource->sequenceId;
    }
  }

  // optional: sRSResourceSet_List
  if (f1_sRSConfig->sRSResourceSet_List) {
    sRSConfig->sRSResourceSet_List = calloc_or_fail(1, sizeof(*sRSConfig->sRSResourceSet_List));
    f1ap_srs_resource_set_list_t *srs_resource_set_list = sRSConfig->sRSResourceSet_List;
    uint32_t srs_resource_set_list_length = f1_sRSConfig->sRSResourceSet_List->list.count;
    srs_resource_set_list->srs_resource_set_list_length = srs_resource_set_list_length;
    srs_resource_set_list->srs_resource_set =
        calloc_or_fail(srs_resource_set_list_length, sizeof(*srs_resource_set_list->srs_resource_set));
    for (int i = 0; i < srs_resource_set_list_length; i++) {
      F1AP_SRSResourceSet_t *f1_srs_resource_set = f1_sRSConfig->sRSResourceSet_List->list.array[i];
      f1ap_srs_resource_set_t *srs_resource_set = &srs_resource_set_list->srs_resource_set[i];
      srs_resource_set->sRSResourceSetID = f1_srs_resource_set->sRSResourceSetID;
      uint8_t srs_resource_id_list_length = f1_srs_resource_set->sRSResourceID_List.list.count;
      srs_resource_set->sRSResourceID_List.srs_resource_id_list_length = srs_resource_id_list_length;
      srs_resource_set->sRSResourceID_List.srs_resource_id =
          calloc_or_fail(srs_resource_id_list_length, sizeof(*srs_resource_set->sRSResourceID_List.srs_resource_id));
      for (int j = 0; j < srs_resource_id_list_length; j++) {
        F1AP_SRSResourceID_t *f1_srs_resource_id = f1_srs_resource_set->sRSResourceID_List.list.array[j];
        srs_resource_set->sRSResourceID_List.srs_resource_id[j] = *f1_srs_resource_id;
      }

      switch (f1_srs_resource_set->resourceSetType.present) {
        case F1AP_ResourceSetType_PR_NOTHING:
          srs_resource_set->resourceSetType.present = F1AP_RESOURCE_SET_TYPE_PR_NOTHING;
          break;
        case F1AP_ResourceSetType_PR_periodic:
          srs_resource_set->resourceSetType.present = F1AP_RESOURCE_SET_TYPE_PR_PERIODIC;
          srs_resource_set->resourceSetType.choice.periodic.periodicSet =
              f1_srs_resource_set->resourceSetType.choice.periodic->periodicSet;
          break;
        case F1AP_ResourceSetType_PR_semi_persistent:
          srs_resource_set->resourceSetType.present = F1AP_RESOURCE_SET_TYPE_PR_SEMI_PERSISTENT;
          srs_resource_set->resourceSetType.choice.semi_persistent.semi_persistentSet =
              f1_srs_resource_set->resourceSetType.choice.semi_persistent->semi_persistentSet;
          break;
        case F1AP_ResourceSetType_PR_aperiodic:
          srs_resource_set->resourceSetType.present = F1AP_RESOURCE_SET_TYPE_PR_APERIODIC;
          srs_resource_set->resourceSetType.choice.aperiodic.sRSResourceTrigger =
              f1_srs_resource_set->resourceSetType.choice.aperiodic->sRSResourceTrigger_List;
          srs_resource_set->resourceSetType.choice.aperiodic.slotoffset =
              f1_srs_resource_set->resourceSetType.choice.aperiodic->slotoffset;
          break;
        default:
          AssertFatal(false, "illegal resource set type %d\n", f1_srs_resource_set->resourceSetType.present);
          break;
      }
    }
  }

  // optional: posSRSResourceSet_List
  if (f1_sRSConfig->posSRSResourceSet_List) {
    sRSConfig->posSRSResourceSet_List = calloc_or_fail(1, sizeof(*sRSConfig->posSRSResourceSet_List));
    f1ap_pos_srs_resource_set_list_t *pos_srs_resource_set_list = sRSConfig->posSRSResourceSet_List;
    uint32_t pos_srs_resource_set_list_length = f1_sRSConfig->posSRSResourceSet_List->list.count;
    pos_srs_resource_set_list->pos_srs_resource_set_list_length = pos_srs_resource_set_list_length;
    pos_srs_resource_set_list->pos_srs_resource_set_item =
        calloc_or_fail(pos_srs_resource_set_list_length, sizeof(*pos_srs_resource_set_list->pos_srs_resource_set_item));
    for (int i = 0; i < pos_srs_resource_set_list_length; i++) {
      F1AP_PosSRSResourceSet_Item_t *f1_pos_srs_resource_set = f1_sRSConfig->posSRSResourceSet_List->list.array[i];
      f1ap_pos_srs_resource_set_item_t *pos_srs_resource_set = &pos_srs_resource_set_list->pos_srs_resource_set_item[i];
      pos_srs_resource_set->possrsResourceSetID = f1_pos_srs_resource_set->possrsResourceSetID;
      uint8_t pos_srs_resource_id_list_length = f1_pos_srs_resource_set->possRSResourceID_List.list.count;
      pos_srs_resource_set->possRSResourceID_List.pos_srs_resource_id_list_length = pos_srs_resource_id_list_length;
      pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id =
          calloc_or_fail(pos_srs_resource_id_list_length, sizeof(*pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id));
      for (int j = 0; j < pos_srs_resource_id_list_length; j++) {
        F1AP_SRSPosResourceID_t *f1_pos_srs_resource_id = f1_pos_srs_resource_set->possRSResourceID_List.list.array[j];
        pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id[j] = *f1_pos_srs_resource_id;
      }

      switch (f1_pos_srs_resource_set->posresourceSetType.present) {
        case F1AP_PosResourceSetType_PR_NOTHING:
          pos_srs_resource_set->posresourceSetType.present = F1AP_POS_RESOURCE_SET_TYPE_PR_NOTHING;
          break;
        case F1AP_PosResourceSetType_PR_periodic:
          pos_srs_resource_set->posresourceSetType.present = F1AP_POS_RESOURCE_SET_TYPE_PR_PERIODIC;
          pos_srs_resource_set->posresourceSetType.choice.periodic.posperiodicSet =
              f1_pos_srs_resource_set->posresourceSetType.choice.periodic->posperiodicSet;
          break;
        case F1AP_PosResourceSetType_PR_semi_persistent:
          pos_srs_resource_set->posresourceSetType.present = F1AP_POS_RESOURCE_SET_TYPE_PR_SEMI_PERSISTENT;
          pos_srs_resource_set->posresourceSetType.choice.semi_persistent.possemi_persistentSet =
              f1_pos_srs_resource_set->posresourceSetType.choice.semi_persistent->possemi_persistentSet;
          break;
        case F1AP_PosResourceSetType_PR_aperiodic:
          pos_srs_resource_set->posresourceSetType.present = F1AP_POS_RESOURCE_SET_TYPE_PR_APERIODIC;
          pos_srs_resource_set->posresourceSetType.choice.aperiodic.sRSResourceTrigger_List =
              f1_pos_srs_resource_set->posresourceSetType.choice.aperiodic->sRSResourceTrigger_List;
          break;
        default:
          AssertFatal(false, "illegal resource set type pos %d\n", f1_pos_srs_resource_set->posresourceSetType.present);
          break;
      }
    }
  }
}

static void decode_srs_carrier_list(F1AP_SRSCarrier_List_Item_t *f1_srs_carrier_list_item,
                                    f1ap_srs_carrier_list_item_t *srs_carrier_list_item)
{
  // pointA
  srs_carrier_list_item->pointA = f1_srs_carrier_list_item->pointA;

  // Uplink Channel BW-PerSCS-List
  f1ap_uplink_channel_bw_per_scs_list_t *uplink_channel_bw_per_scs_list = &srs_carrier_list_item->uplink_channel_bw_per_scs_list;
  F1AP_UplinkChannelBW_PerSCS_List_t *f1_uplink_channel_bw_per_scs_list = &f1_srs_carrier_list_item->uplinkChannelBW_PerSCS_List;

  uint32_t scs_specific_carrier_list_length = f1_uplink_channel_bw_per_scs_list->list.count;
  AssertFatal(scs_specific_carrier_list_length > 0, "Atleast 1 uplink channel bw per scs list should be present\n");
  uplink_channel_bw_per_scs_list->scs_specific_carrier_list_length = scs_specific_carrier_list_length;
  uplink_channel_bw_per_scs_list->scs_specific_carrier =
      calloc_or_fail(scs_specific_carrier_list_length, sizeof(*uplink_channel_bw_per_scs_list->scs_specific_carrier));
  for (int i = 0; i < scs_specific_carrier_list_length; i++) {
    F1AP_SCS_SpecificCarrier_t *f1_scs_specific_carrier = f1_uplink_channel_bw_per_scs_list->list.array[i];
    f1ap_scs_specific_carrier_t *scs_specific_carrier = &uplink_channel_bw_per_scs_list->scs_specific_carrier[i];
    // offset to carrier
    scs_specific_carrier->offsetToCarrier = f1_scs_specific_carrier->offsetToCarrier;
    // subcarrier spacing
    switch (f1_scs_specific_carrier->subcarrierSpacing) {
      case F1AP_SCS_SpecificCarrier__subcarrierSpacing_kHz15:
        scs_specific_carrier->subcarrierSpacing = F1AP_SUBCARRIER_SPACING_15KHZ;
        break;
      case F1AP_SCS_SpecificCarrier__subcarrierSpacing_kHz30:
        scs_specific_carrier->subcarrierSpacing = F1AP_SUBCARRIER_SPACING_30KHZ;
        break;
      case F1AP_SCS_SpecificCarrier__subcarrierSpacing_kHz60:
        scs_specific_carrier->subcarrierSpacing = F1AP_SUBCARRIER_SPACING_60KHZ;
        break;
      case F1AP_SCS_SpecificCarrier__subcarrierSpacing_kHz120:
        scs_specific_carrier->subcarrierSpacing = F1AP_SUBCARRIER_SPACING_120KHZ;
        break;
      default:
        AssertFatal(false, "illegal subcarrier spacing %ld\n", f1_scs_specific_carrier->subcarrierSpacing);
        break;
    }
    // carrier bandwidth
    scs_specific_carrier->carrierBandwidth = f1_scs_specific_carrier->carrierBandwidth;
  }

  // Active UL BWP
  F1AP_ActiveULBWP_t *f1_active_ul_bwp = &f1_srs_carrier_list_item->activeULBWP;
  f1ap_active_ul_bwp_t *active_ul_bwp = &srs_carrier_list_item->active_ul_bwp;

  // location and bandwidth
  active_ul_bwp->locationAndBandwidth = f1_active_ul_bwp->locationAndBandwidth;
  // subcarrier spacing
  switch (f1_active_ul_bwp->subcarrierSpacing) {
    case F1AP_ActiveULBWP__subcarrierSpacing_kHz15:
      active_ul_bwp->subcarrierSpacing = F1AP_SUBCARRIER_SPACING_15KHZ;
      break;
    case F1AP_ActiveULBWP__subcarrierSpacing_kHz30:
      active_ul_bwp->subcarrierSpacing = F1AP_SUBCARRIER_SPACING_30KHZ;
      break;
    case F1AP_ActiveULBWP__subcarrierSpacing_kHz60:
      active_ul_bwp->subcarrierSpacing = F1AP_SUBCARRIER_SPACING_60KHZ;
      break;
    case F1AP_ActiveULBWP__subcarrierSpacing_kHz120:
      active_ul_bwp->subcarrierSpacing = F1AP_SUBCARRIER_SPACING_120KHZ;
      break;
    default:
      AssertFatal(false, "illegal subcarrier spacing %ld\n", f1_active_ul_bwp->subcarrierSpacing);
      break;
  }

  // cyclic prefix
  if (f1_active_ul_bwp->cyclicPrefix == F1AP_ActiveULBWP__cyclicPrefix_normal)
    active_ul_bwp->cyclicPrefix = F1AP_CP_TYPE_NORMAL;
  else
    active_ul_bwp->cyclicPrefix = F1AP_CP_TYPE_EXTENDED;

  // Tx Direct Current Location
  active_ul_bwp->txDirectCurrentLocation = f1_active_ul_bwp->txDirectCurrentLocation;

  // SRS Config
  F1AP_SRSConfig_t *f1_sRSConfig = &f1_active_ul_bwp->sRSConfig;
  f1ap_srs_config_t *sRSConfig = &active_ul_bwp->sRSConfig;
  decode_srs_config(f1_sRSConfig, sRSConfig);
}

static void cp_srs_config(f1ap_srs_config_t *f1_sRSConfig, f1ap_srs_config_t *sRSConfig)
{
  // optional: sRSResource_List
  if (sRSConfig->sRSResource_List) {
    f1ap_srs_resource_list_t *srs_resource_list = sRSConfig->sRSResource_List;
    f1_sRSConfig->sRSResource_List = calloc_or_fail(1, sizeof(*f1_sRSConfig->sRSResource_List));
    f1ap_srs_resource_list_t *f1_srs_resource_list = f1_sRSConfig->sRSResource_List;
    uint32_t srs_resource_list_length = srs_resource_list->srs_resource_list_length;
    f1_srs_resource_list->srs_resource_list_length = srs_resource_list_length;
    f1_srs_resource_list->srs_resource = calloc_or_fail(srs_resource_list_length, sizeof(*f1_srs_resource_list->srs_resource));
    for (int i = 0; i < srs_resource_list_length; i++) {
      f1ap_srs_resource_t *srs_resource = &srs_resource_list->srs_resource[i];
      f1ap_srs_resource_t *f1_srs_resource = &f1_srs_resource_list->srs_resource[i];
      f1_srs_resource->sRSResourceID = srs_resource->sRSResourceID;
      f1_srs_resource->nrofSRS_Ports = srs_resource->nrofSRS_Ports;

      f1_srs_resource->transmissionComb.present = srs_resource->transmissionComb.present;
      switch (srs_resource->transmissionComb.present) {
        case F1AP_TRANSMISSION_COMB_PR_NOTHING:
          // nothing to copy
          break;
        case F1AP_TRANSMISSION_COMB_PR_N2:
          f1_srs_resource->transmissionComb.choice.n2.combOffset_n2 = srs_resource->transmissionComb.choice.n2.combOffset_n2;
          f1_srs_resource->transmissionComb.choice.n2.cyclicShift_n2 = srs_resource->transmissionComb.choice.n2.cyclicShift_n2;
          break;
        case F1AP_TRANSMISSION_COMB_PR_N4:
          f1_srs_resource->transmissionComb.choice.n4.combOffset_n4 = srs_resource->transmissionComb.choice.n4.combOffset_n4;
          f1_srs_resource->transmissionComb.choice.n4.cyclicShift_n4 = srs_resource->transmissionComb.choice.n4.cyclicShift_n4;
          break;
        default:
          AssertFatal(false, "illegal transmissionComb %d\n", srs_resource->transmissionComb.present);
          break;
      }

      f1_srs_resource->startPosition = srs_resource->startPosition;
      f1_srs_resource->nrofSymbols = srs_resource->nrofSymbols;
      f1_srs_resource->repetitionFactor = srs_resource->repetitionFactor;
      f1_srs_resource->freqDomainPosition = srs_resource->freqDomainPosition;
      f1_srs_resource->freqDomainShift = srs_resource->freqDomainShift;
      f1_srs_resource->c_SRS = srs_resource->c_SRS;
      f1_srs_resource->b_SRS = srs_resource->b_SRS;
      f1_srs_resource->b_hop = srs_resource->b_hop;
      f1_srs_resource->groupOrSequenceHopping = srs_resource->groupOrSequenceHopping;
      f1_srs_resource->resourceType.present = srs_resource->resourceType.present;

      if (srs_resource->resourceType.present == F1AP_RESOURCE_TYPE_PR_NOTHING) {
        // nothing to copy
      } else if (srs_resource->resourceType.present == F1AP_RESOURCE_TYPE_PR_PERIODIC) {
        f1_srs_resource->resourceType.choice.periodic.periodicity = srs_resource->resourceType.choice.periodic.periodicity;
        f1_srs_resource->resourceType.choice.periodic.offset = srs_resource->resourceType.choice.periodic.offset;
      } else if (srs_resource->resourceType.present == F1AP_RESOURCE_TYPE_PR_SEMI_PERSISTENT) {
        f1_srs_resource->resourceType.choice.semi_persistent.periodicity =
            srs_resource->resourceType.choice.semi_persistent.periodicity;
        f1_srs_resource->resourceType.choice.semi_persistent.offset = srs_resource->resourceType.choice.semi_persistent.offset;
      } else if (srs_resource->resourceType.present == F1AP_RESOURCE_TYPE_PR_APERIODIC) {
        f1_srs_resource->resourceType.choice.aperiodic.aperiodicResourceType =
            srs_resource->resourceType.choice.aperiodic.aperiodicResourceType;
      } else {
        AssertFatal(false, "illegal resourceType %d\n", srs_resource->resourceType.present);
      }

      f1_srs_resource->sequenceId = srs_resource->sequenceId;
    }
  }

  // optional: posSRSResource_List
  if (sRSConfig->posSRSResource_List) {
    f1ap_pos_srs_resource_list_t *pos_srs_resource_list = sRSConfig->posSRSResource_List;
    f1_sRSConfig->posSRSResource_List = calloc_or_fail(1, sizeof(*f1_sRSConfig->posSRSResource_List));
    f1ap_pos_srs_resource_list_t *f1_pos_srs_resource_list = f1_sRSConfig->posSRSResource_List;
    uint32_t pos_srs_resource_list_length = pos_srs_resource_list->pos_srs_resource_list_length;
    f1_pos_srs_resource_list->pos_srs_resource_list_length = pos_srs_resource_list_length;
    f1_pos_srs_resource_list->pos_srs_resource_item =
        calloc_or_fail(pos_srs_resource_list_length, sizeof(*f1_pos_srs_resource_list->pos_srs_resource_item));
    for (int i = 0; i < pos_srs_resource_list_length; i++) {
      f1ap_pos_srs_resource_item_t *pos_srs_resource = &pos_srs_resource_list->pos_srs_resource_item[i];
      f1ap_pos_srs_resource_item_t *f1_pos_srs_resource = &f1_pos_srs_resource_list->pos_srs_resource_item[i];
      f1_pos_srs_resource->srs_PosResourceId = pos_srs_resource->srs_PosResourceId;
      f1_pos_srs_resource->transmissionCombPos.present = pos_srs_resource->transmissionCombPos.present;

      switch (pos_srs_resource->transmissionCombPos.present) {
        case F1AP_TRANSMISSION_COMB_POS_PR_NOTHING:
          // nothing to copy
          break;
        case F1AP_TRANSMISSION_COMB_POS_PR_N2:
          f1_pos_srs_resource->transmissionCombPos.choice.n2.combOffset_n2 =
              pos_srs_resource->transmissionCombPos.choice.n2.combOffset_n2;
          f1_pos_srs_resource->transmissionCombPos.choice.n2.cyclicShift_n2 =
              pos_srs_resource->transmissionCombPos.choice.n2.cyclicShift_n2;
          break;
        case F1AP_TRANSMISSION_COMB_POS_PR_N4:
          f1_pos_srs_resource->transmissionCombPos.choice.n4.combOffset_n4 =
              pos_srs_resource->transmissionCombPos.choice.n4.combOffset_n4;
          f1_pos_srs_resource->transmissionCombPos.choice.n4.cyclicShift_n4 =
              pos_srs_resource->transmissionCombPos.choice.n4.cyclicShift_n4;
          break;
        case F1AP_TRANSMISSION_COMB_POS_PR_N8:
          f1_pos_srs_resource->transmissionCombPos.choice.n8.combOffset_n8 =
              pos_srs_resource->transmissionCombPos.choice.n8.combOffset_n8;
          f1_pos_srs_resource->transmissionCombPos.choice.n8.cyclicShift_n8 =
              pos_srs_resource->transmissionCombPos.choice.n8.cyclicShift_n8;
          break;
        default:
          AssertFatal(false, "illegal transmissionComb %d\n", pos_srs_resource->transmissionCombPos.present);
          break;
      }

      f1_pos_srs_resource->startPosition = pos_srs_resource->startPosition;
      f1_pos_srs_resource->nrofSymbols = pos_srs_resource->nrofSymbols;
      f1_pos_srs_resource->freqDomainShift = pos_srs_resource->freqDomainShift;
      f1_pos_srs_resource->c_SRS = pos_srs_resource->c_SRS;
      f1_pos_srs_resource->groupOrSequenceHopping = pos_srs_resource->groupOrSequenceHopping;

      f1_pos_srs_resource->resourceTypePos.present = pos_srs_resource->resourceTypePos.present;
      if (pos_srs_resource->resourceTypePos.present == F1AP_RESOURCE_TYPE_POS_PR_NOTHING) {
        // nothing to copy
      } else if (pos_srs_resource->resourceTypePos.present == F1AP_RESOURCE_TYPE_POS_PR_PERIODIC) {
        f1_pos_srs_resource->resourceTypePos.choice.periodic.periodicity =
            pos_srs_resource->resourceTypePos.choice.periodic.periodicity;
        f1_pos_srs_resource->resourceTypePos.choice.periodic.offset = pos_srs_resource->resourceTypePos.choice.periodic.offset;
      } else if (pos_srs_resource->resourceTypePos.present == F1AP_RESOURCE_TYPE_POS_PR_SEMI_PERSISTENT) {
        f1_pos_srs_resource->resourceTypePos.choice.semi_persistent.periodicity =
            pos_srs_resource->resourceTypePos.choice.semi_persistent.periodicity;
        f1_pos_srs_resource->resourceTypePos.choice.semi_persistent.offset =
            pos_srs_resource->resourceTypePos.choice.semi_persistent.offset;
      } else if (pos_srs_resource->resourceTypePos.present == F1AP_RESOURCE_TYPE_POS_PR_APERIODIC) {
        f1_pos_srs_resource->resourceTypePos.choice.aperiodic.slotOffset =
            pos_srs_resource->resourceTypePos.choice.aperiodic.slotOffset;
      } else {
        AssertFatal(false, "illegal resourceType %d\n", pos_srs_resource->resourceTypePos.present);
      }

      f1_pos_srs_resource->sequenceId = pos_srs_resource->sequenceId;
    }
  }

  // optional: sRSResourceSet_List
  if (sRSConfig->sRSResourceSet_List) {
    f1ap_srs_resource_set_list_t *srs_resource_set_list = sRSConfig->sRSResourceSet_List;
    f1_sRSConfig->sRSResourceSet_List = calloc_or_fail(1, sizeof(*f1_sRSConfig->sRSResourceSet_List));
    f1ap_srs_resource_set_list_t *f1_srs_resource_set_list = f1_sRSConfig->sRSResourceSet_List;
    uint32_t srs_resource_set_list_length = srs_resource_set_list->srs_resource_set_list_length;
    f1_srs_resource_set_list->srs_resource_set_list_length = srs_resource_set_list_length;
    f1_srs_resource_set_list->srs_resource_set =
        calloc_or_fail(srs_resource_set_list_length, sizeof(*f1_srs_resource_set_list->srs_resource_set));
    for (int i = 0; i < srs_resource_set_list_length; i++) {
      f1ap_srs_resource_set_t *srs_resource_set = &srs_resource_set_list->srs_resource_set[i];
      f1ap_srs_resource_set_t *f1_srs_resource_set = &f1_srs_resource_set_list->srs_resource_set[i];
      f1_srs_resource_set->sRSResourceSetID = srs_resource_set->sRSResourceSetID;
      uint8_t srs_resource_id_list_length = srs_resource_set->sRSResourceID_List.srs_resource_id_list_length;
      f1_srs_resource_set->sRSResourceID_List.srs_resource_id_list_length = srs_resource_id_list_length;
      f1_srs_resource_set->sRSResourceID_List.srs_resource_id =
          calloc_or_fail(srs_resource_id_list_length, sizeof(*f1_srs_resource_set->sRSResourceID_List.srs_resource_id));
      for (int j = 0; j < srs_resource_id_list_length; j++) {
        f1_srs_resource_set->sRSResourceID_List.srs_resource_id[j] = srs_resource_set->sRSResourceID_List.srs_resource_id[j];
      }

      f1_srs_resource_set->resourceSetType.present = srs_resource_set->resourceSetType.present;
      switch (srs_resource_set->resourceSetType.present) {
        case F1AP_RESOURCE_SET_TYPE_PR_NOTHING:
          // nothing to copy
          break;
        case F1AP_RESOURCE_SET_TYPE_PR_PERIODIC:
          f1_srs_resource_set->resourceSetType.choice.periodic.periodicSet =
              srs_resource_set->resourceSetType.choice.periodic.periodicSet;
          break;
        case F1AP_RESOURCE_SET_TYPE_PR_SEMI_PERSISTENT:
          f1_srs_resource_set->resourceSetType.choice.semi_persistent.semi_persistentSet =
              srs_resource_set->resourceSetType.choice.semi_persistent.semi_persistentSet;
          break;
        case F1AP_RESOURCE_SET_TYPE_PR_APERIODIC:
          f1_srs_resource_set->resourceSetType.choice.aperiodic.sRSResourceTrigger =
              f1_srs_resource_set->resourceSetType.choice.aperiodic.sRSResourceTrigger;
          f1_srs_resource_set->resourceSetType.choice.aperiodic.slotoffset =
              srs_resource_set->resourceSetType.choice.aperiodic.slotoffset;
          break;
        default:
          AssertFatal(false, "illegal resource set type %d\n", srs_resource_set->resourceSetType.present);
          break;
      }
    }
  }

  // optional: posSRSResourceSet_List
  if (sRSConfig->posSRSResourceSet_List) {
    f1ap_pos_srs_resource_set_list_t *pos_srs_resource_set_list = sRSConfig->posSRSResourceSet_List;
    f1_sRSConfig->posSRSResourceSet_List = calloc_or_fail(1, sizeof(*f1_sRSConfig->posSRSResourceSet_List));
    f1ap_pos_srs_resource_set_list_t *f1_pos_srs_resource_set_list = f1_sRSConfig->posSRSResourceSet_List;
    uint32_t pos_srs_resource_set_list_length = pos_srs_resource_set_list->pos_srs_resource_set_list_length;
    f1_pos_srs_resource_set_list->pos_srs_resource_set_list_length = pos_srs_resource_set_list_length;
    f1_pos_srs_resource_set_list->pos_srs_resource_set_item =
        calloc_or_fail(pos_srs_resource_set_list_length, sizeof(*f1_pos_srs_resource_set_list->pos_srs_resource_set_item));
    for (int i = 0; i < pos_srs_resource_set_list_length; i++) {
      f1ap_pos_srs_resource_set_item_t *pos_srs_resource_set = &pos_srs_resource_set_list->pos_srs_resource_set_item[i];
      f1ap_pos_srs_resource_set_item_t *f1_pos_srs_resource_set = &f1_pos_srs_resource_set_list->pos_srs_resource_set_item[i];
      f1_pos_srs_resource_set->possrsResourceSetID = pos_srs_resource_set->possrsResourceSetID;
      uint8_t pos_srs_resource_id_list_length = pos_srs_resource_set->possRSResourceID_List.pos_srs_resource_id_list_length;
      f1_pos_srs_resource_set->possRSResourceID_List.pos_srs_resource_id_list_length = pos_srs_resource_id_list_length;
      f1_pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id =
          calloc_or_fail(pos_srs_resource_id_list_length,
                         sizeof(*f1_pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id));
      for (int j = 0; j < pos_srs_resource_id_list_length; j++) {
        f1_pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id[j] =
            pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id[j];
      }

      f1_pos_srs_resource_set->posresourceSetType.present = pos_srs_resource_set->posresourceSetType.present;
      switch (pos_srs_resource_set->posresourceSetType.present) {
        case F1AP_POS_RESOURCE_SET_TYPE_PR_NOTHING:
          // nothing to copy
          break;
        case F1AP_POS_RESOURCE_SET_TYPE_PR_PERIODIC:
          f1_pos_srs_resource_set->posresourceSetType.choice.periodic.posperiodicSet =
              pos_srs_resource_set->posresourceSetType.choice.periodic.posperiodicSet;
          break;
        case F1AP_POS_RESOURCE_SET_TYPE_PR_SEMI_PERSISTENT:
          f1_pos_srs_resource_set->posresourceSetType.choice.semi_persistent.possemi_persistentSet =
              pos_srs_resource_set->posresourceSetType.choice.semi_persistent.possemi_persistentSet;
          break;
        case F1AP_POS_RESOURCE_SET_TYPE_PR_APERIODIC:
          f1_pos_srs_resource_set->posresourceSetType.choice.aperiodic.sRSResourceTrigger_List =
              pos_srs_resource_set->posresourceSetType.choice.aperiodic.sRSResourceTrigger_List;
          break;
        default:
          AssertFatal(false, "illegal resource set type pos %d\n", pos_srs_resource_set->posresourceSetType.present);
          break;
      }
    }
  }
}

static void cp_srs_carrier_list(f1ap_srs_carrier_list_item_t *f1_srs_carrier_list_item,
                                f1ap_srs_carrier_list_item_t *srs_carrier_list_item)
{
  // pointA
  f1_srs_carrier_list_item->pointA = srs_carrier_list_item->pointA;

  // Uplink Channel BW-PerSCS-List
  f1ap_uplink_channel_bw_per_scs_list_t *uplink_channel_bw_per_scs_list = &srs_carrier_list_item->uplink_channel_bw_per_scs_list;
  f1ap_uplink_channel_bw_per_scs_list_t *f1_uplink_channel_bw_per_scs_list =
      &f1_srs_carrier_list_item->uplink_channel_bw_per_scs_list;

  uint32_t scs_specific_carrier_list_length = uplink_channel_bw_per_scs_list->scs_specific_carrier_list_length;
  f1_uplink_channel_bw_per_scs_list->scs_specific_carrier_list_length = scs_specific_carrier_list_length;
  f1_uplink_channel_bw_per_scs_list->scs_specific_carrier =
      calloc_or_fail(scs_specific_carrier_list_length, sizeof(*f1_uplink_channel_bw_per_scs_list->scs_specific_carrier));
  for (int i = 0; i < scs_specific_carrier_list_length; i++) {
    f1ap_scs_specific_carrier_t *scs_specific_carrier = &uplink_channel_bw_per_scs_list->scs_specific_carrier[i];
    f1ap_scs_specific_carrier_t *f1_scs_specific_carrier = &f1_uplink_channel_bw_per_scs_list->scs_specific_carrier[i];
    // offset to carrier
    f1_scs_specific_carrier->offsetToCarrier = scs_specific_carrier->offsetToCarrier;
    // subcarrier spacing
    f1_scs_specific_carrier->subcarrierSpacing = scs_specific_carrier->subcarrierSpacing;
    // carrier bandwidth
    f1_scs_specific_carrier->carrierBandwidth = scs_specific_carrier->carrierBandwidth;
  }

  // Active UL BWP
  f1ap_active_ul_bwp_t *f1_active_ul_bwp = &f1_srs_carrier_list_item->active_ul_bwp;
  f1ap_active_ul_bwp_t *active_ul_bwp = &srs_carrier_list_item->active_ul_bwp;

  // location and bandwidth
  f1_active_ul_bwp->locationAndBandwidth = active_ul_bwp->locationAndBandwidth;
  // subcarrier spacing
  f1_active_ul_bwp->subcarrierSpacing = active_ul_bwp->subcarrierSpacing;

  // cyclic prefix
  f1_active_ul_bwp->cyclicPrefix = active_ul_bwp->cyclicPrefix;

  // Tx Direct Current Location
  f1_active_ul_bwp->txDirectCurrentLocation = active_ul_bwp->txDirectCurrentLocation;

  // SRS Config
  f1ap_srs_config_t *f1_sRSConfig = &f1_active_ul_bwp->sRSConfig;
  f1ap_srs_config_t *sRSConfig = &active_ul_bwp->sRSConfig;
  cp_srs_config(f1_sRSConfig, sRSConfig);
}

static bool eq_srs_config(f1ap_srs_config_t *f1_sRSConfig, f1ap_srs_config_t *sRSConfig)
{
  // optional: sRSResource_List
  if ((f1_sRSConfig->sRSResource_List == NULL) != (sRSConfig->sRSResource_List == NULL)) {
    return false;
  }
  if (sRSConfig->sRSResource_List) {
    f1ap_srs_resource_list_t *srs_resource_list = sRSConfig->sRSResource_List;
    f1ap_srs_resource_list_t *f1_srs_resource_list = f1_sRSConfig->sRSResource_List;
    uint32_t srs_resource_list_length = srs_resource_list->srs_resource_list_length;
    _F1_EQ_CHECK_INT(f1_srs_resource_list->srs_resource_list_length, srs_resource_list_length);
    for (int i = 0; i < srs_resource_list_length; i++) {
      f1ap_srs_resource_t *srs_resource = &srs_resource_list->srs_resource[i];
      f1ap_srs_resource_t *f1_srs_resource = &f1_srs_resource_list->srs_resource[i];
      _F1_EQ_CHECK_INT(f1_srs_resource->sRSResourceID, srs_resource->sRSResourceID);
      _F1_EQ_CHECK_INT(f1_srs_resource->nrofSRS_Ports, srs_resource->nrofSRS_Ports);
      _F1_EQ_CHECK_INT(f1_srs_resource->transmissionComb.present, srs_resource->transmissionComb.present);
      switch (srs_resource->transmissionComb.present) {
        case F1AP_TRANSMISSION_COMB_PR_NOTHING:
          // nothing to check
          break;
        case F1AP_TRANSMISSION_COMB_PR_N2:
          _F1_EQ_CHECK_INT(f1_srs_resource->transmissionComb.choice.n2.combOffset_n2,
                           srs_resource->transmissionComb.choice.n2.combOffset_n2);
          _F1_EQ_CHECK_INT(f1_srs_resource->transmissionComb.choice.n2.cyclicShift_n2,
                           srs_resource->transmissionComb.choice.n2.cyclicShift_n2);
          break;
        case F1AP_TRANSMISSION_COMB_PR_N4:
          _F1_EQ_CHECK_INT(f1_srs_resource->transmissionComb.choice.n4.combOffset_n4,
                           srs_resource->transmissionComb.choice.n4.combOffset_n4);
          _F1_EQ_CHECK_INT(f1_srs_resource->transmissionComb.choice.n4.cyclicShift_n4,
                           srs_resource->transmissionComb.choice.n4.cyclicShift_n4);
          break;
        default:
          AssertFatal(false, "illegal transmissionComb %d\n", srs_resource->transmissionComb.present);
          break;
      }

      _F1_EQ_CHECK_INT(f1_srs_resource->startPosition, srs_resource->startPosition);
      _F1_EQ_CHECK_INT(f1_srs_resource->nrofSymbols, srs_resource->nrofSymbols);
      _F1_EQ_CHECK_INT(f1_srs_resource->repetitionFactor, srs_resource->repetitionFactor);
      _F1_EQ_CHECK_INT(f1_srs_resource->freqDomainPosition, srs_resource->freqDomainPosition);
      _F1_EQ_CHECK_INT(f1_srs_resource->freqDomainShift, srs_resource->freqDomainShift);
      _F1_EQ_CHECK_INT(f1_srs_resource->c_SRS, srs_resource->c_SRS);
      _F1_EQ_CHECK_INT(f1_srs_resource->b_SRS, srs_resource->b_SRS);
      _F1_EQ_CHECK_INT(f1_srs_resource->b_hop, srs_resource->b_hop);
      _F1_EQ_CHECK_INT(f1_srs_resource->groupOrSequenceHopping, srs_resource->groupOrSequenceHopping);
      _F1_EQ_CHECK_INT(f1_srs_resource->resourceType.present, srs_resource->resourceType.present);

      if (srs_resource->resourceType.present == F1AP_RESOURCE_TYPE_PR_NOTHING) {
        // nothing to check
      } else if (srs_resource->resourceType.present == F1AP_RESOURCE_TYPE_PR_PERIODIC) {
        _F1_EQ_CHECK_INT(f1_srs_resource->resourceType.choice.periodic.periodicity,
                         srs_resource->resourceType.choice.periodic.periodicity);
        _F1_EQ_CHECK_INT(f1_srs_resource->resourceType.choice.periodic.offset, srs_resource->resourceType.choice.periodic.offset);
      } else if (srs_resource->resourceType.present == F1AP_RESOURCE_TYPE_PR_SEMI_PERSISTENT) {
        _F1_EQ_CHECK_INT(f1_srs_resource->resourceType.choice.semi_persistent.periodicity,
                         srs_resource->resourceType.choice.semi_persistent.periodicity);
        _F1_EQ_CHECK_INT(f1_srs_resource->resourceType.choice.semi_persistent.offset,
                         srs_resource->resourceType.choice.semi_persistent.offset);
      } else if (srs_resource->resourceType.present == F1AP_RESOURCE_TYPE_PR_APERIODIC) {
        _F1_EQ_CHECK_INT(f1_srs_resource->resourceType.choice.aperiodic.aperiodicResourceType,
                         srs_resource->resourceType.choice.aperiodic.aperiodicResourceType);
      } else {
        AssertFatal(false, "illegal resourceType %d\n", srs_resource->resourceType.present);
      }

      _F1_EQ_CHECK_INT(f1_srs_resource->sequenceId, srs_resource->sequenceId);
    }
  }

  // optional: posSRSResource_List
  if ((f1_sRSConfig->posSRSResource_List == NULL) != (sRSConfig->posSRSResource_List == NULL)) {
    return false;
  }
  if (sRSConfig->posSRSResource_List) {
    f1ap_pos_srs_resource_list_t *pos_srs_resource_list = sRSConfig->posSRSResource_List;
    f1ap_pos_srs_resource_list_t *f1_pos_srs_resource_list = f1_sRSConfig->posSRSResource_List;
    uint32_t pos_srs_resource_list_length = pos_srs_resource_list->pos_srs_resource_list_length;
    _F1_EQ_CHECK_INT(f1_pos_srs_resource_list->pos_srs_resource_list_length, pos_srs_resource_list_length);
    for (int i = 0; i < pos_srs_resource_list_length; i++) {
      f1ap_pos_srs_resource_item_t *pos_srs_resource = &pos_srs_resource_list->pos_srs_resource_item[i];
      f1ap_pos_srs_resource_item_t *f1_pos_srs_resource = &f1_pos_srs_resource_list->pos_srs_resource_item[i];
      _F1_EQ_CHECK_INT(f1_pos_srs_resource->srs_PosResourceId, pos_srs_resource->srs_PosResourceId);
      _F1_EQ_CHECK_INT(f1_pos_srs_resource->transmissionCombPos.present, pos_srs_resource->transmissionCombPos.present);

      switch (pos_srs_resource->transmissionCombPos.present) {
        case F1AP_TRANSMISSION_COMB_POS_PR_NOTHING:
          // nothing to check
          break;
        case F1AP_TRANSMISSION_COMB_POS_PR_N2:
          _F1_EQ_CHECK_INT(f1_pos_srs_resource->transmissionCombPos.choice.n2.combOffset_n2,
                           pos_srs_resource->transmissionCombPos.choice.n2.combOffset_n2);
          _F1_EQ_CHECK_INT(f1_pos_srs_resource->transmissionCombPos.choice.n2.cyclicShift_n2,
                           pos_srs_resource->transmissionCombPos.choice.n2.cyclicShift_n2);
          break;
        case F1AP_TRANSMISSION_COMB_POS_PR_N4:
          _F1_EQ_CHECK_INT(f1_pos_srs_resource->transmissionCombPos.choice.n4.combOffset_n4,
                           pos_srs_resource->transmissionCombPos.choice.n4.combOffset_n4);
          _F1_EQ_CHECK_INT(f1_pos_srs_resource->transmissionCombPos.choice.n4.cyclicShift_n4,
                           pos_srs_resource->transmissionCombPos.choice.n4.cyclicShift_n4);
          break;
        case F1AP_TRANSMISSION_COMB_POS_PR_N8:
          _F1_EQ_CHECK_INT(f1_pos_srs_resource->transmissionCombPos.choice.n8.combOffset_n8,
                           pos_srs_resource->transmissionCombPos.choice.n8.combOffset_n8);
          _F1_EQ_CHECK_INT(f1_pos_srs_resource->transmissionCombPos.choice.n8.cyclicShift_n8,
                           pos_srs_resource->transmissionCombPos.choice.n8.cyclicShift_n8);
          break;
        default:
          AssertFatal(false, "illegal transmissionComb %d\n", pos_srs_resource->transmissionCombPos.present);
          break;
      }

      _F1_EQ_CHECK_INT(f1_pos_srs_resource->startPosition, pos_srs_resource->startPosition);
      _F1_EQ_CHECK_INT(f1_pos_srs_resource->nrofSymbols, pos_srs_resource->nrofSymbols);
      _F1_EQ_CHECK_INT(f1_pos_srs_resource->freqDomainShift, pos_srs_resource->freqDomainShift);
      _F1_EQ_CHECK_INT(f1_pos_srs_resource->c_SRS, pos_srs_resource->c_SRS);
      _F1_EQ_CHECK_INT(f1_pos_srs_resource->groupOrSequenceHopping, pos_srs_resource->groupOrSequenceHopping);

      _F1_EQ_CHECK_INT(f1_pos_srs_resource->resourceTypePos.present, pos_srs_resource->resourceTypePos.present);
      if (pos_srs_resource->resourceTypePos.present == F1AP_RESOURCE_TYPE_POS_PR_NOTHING) {
        // nothing to check
      } else if (pos_srs_resource->resourceTypePos.present == F1AP_RESOURCE_TYPE_POS_PR_PERIODIC) {
        _F1_EQ_CHECK_INT(f1_pos_srs_resource->resourceTypePos.choice.periodic.periodicity,
                         pos_srs_resource->resourceTypePos.choice.periodic.periodicity);
        _F1_EQ_CHECK_INT(f1_pos_srs_resource->resourceTypePos.choice.periodic.offset,
                         pos_srs_resource->resourceTypePos.choice.periodic.offset);
      } else if (pos_srs_resource->resourceTypePos.present == F1AP_RESOURCE_TYPE_POS_PR_SEMI_PERSISTENT) {
        _F1_EQ_CHECK_INT(f1_pos_srs_resource->resourceTypePos.choice.semi_persistent.periodicity,
                         pos_srs_resource->resourceTypePos.choice.semi_persistent.periodicity);
        _F1_EQ_CHECK_INT(f1_pos_srs_resource->resourceTypePos.choice.semi_persistent.offset,
                         pos_srs_resource->resourceTypePos.choice.semi_persistent.offset);
      } else if (pos_srs_resource->resourceTypePos.present == F1AP_RESOURCE_TYPE_POS_PR_APERIODIC) {
        _F1_EQ_CHECK_INT(f1_pos_srs_resource->resourceTypePos.choice.aperiodic.slotOffset,
                         pos_srs_resource->resourceTypePos.choice.aperiodic.slotOffset);
      } else {
        AssertFatal(false, "illegal resourceType %d\n", pos_srs_resource->resourceTypePos.present);
      }

      _F1_EQ_CHECK_INT(f1_pos_srs_resource->sequenceId, pos_srs_resource->sequenceId);
    }
  }

  // optional: sRSResourceSet_List
  if ((f1_sRSConfig->sRSResourceSet_List == NULL) != (sRSConfig->sRSResourceSet_List == NULL)) {
    return false;
  }
  if (sRSConfig->sRSResourceSet_List) {
    f1ap_srs_resource_set_list_t *srs_resource_set_list = sRSConfig->sRSResourceSet_List;
    f1ap_srs_resource_set_list_t *f1_srs_resource_set_list = f1_sRSConfig->sRSResourceSet_List;
    uint32_t srs_resource_set_list_length = srs_resource_set_list->srs_resource_set_list_length;
    _F1_EQ_CHECK_INT(f1_srs_resource_set_list->srs_resource_set_list_length, srs_resource_set_list_length);
    for (int i = 0; i < srs_resource_set_list_length; i++) {
      f1ap_srs_resource_set_t *srs_resource_set = &srs_resource_set_list->srs_resource_set[i];
      f1ap_srs_resource_set_t *f1_srs_resource_set = &f1_srs_resource_set_list->srs_resource_set[i];
      _F1_EQ_CHECK_INT(f1_srs_resource_set->sRSResourceSetID, srs_resource_set->sRSResourceSetID);
      uint8_t srs_resource_id_list_length = srs_resource_set->sRSResourceID_List.srs_resource_id_list_length;
      _F1_EQ_CHECK_INT(f1_srs_resource_set->sRSResourceID_List.srs_resource_id_list_length, srs_resource_id_list_length);
      for (int j = 0; j < srs_resource_id_list_length; j++) {
        _F1_EQ_CHECK_LONG(f1_srs_resource_set->sRSResourceID_List.srs_resource_id[j],
                          srs_resource_set->sRSResourceID_List.srs_resource_id[j]);
      }

      _F1_EQ_CHECK_INT(f1_srs_resource_set->resourceSetType.present, srs_resource_set->resourceSetType.present);
      switch (srs_resource_set->resourceSetType.present) {
        case F1AP_RESOURCE_SET_TYPE_PR_NOTHING:
          // nothing to check
          break;
        case F1AP_RESOURCE_SET_TYPE_PR_PERIODIC:
          _F1_EQ_CHECK_INT(f1_srs_resource_set->resourceSetType.choice.periodic.periodicSet,
                           srs_resource_set->resourceSetType.choice.periodic.periodicSet);
          break;
        case F1AP_RESOURCE_SET_TYPE_PR_SEMI_PERSISTENT:
          _F1_EQ_CHECK_INT(f1_srs_resource_set->resourceSetType.choice.semi_persistent.semi_persistentSet,
                           srs_resource_set->resourceSetType.choice.semi_persistent.semi_persistentSet);
          break;
        case F1AP_RESOURCE_SET_TYPE_PR_APERIODIC:
          _F1_EQ_CHECK_INT(f1_srs_resource_set->resourceSetType.choice.aperiodic.sRSResourceTrigger,
                           f1_srs_resource_set->resourceSetType.choice.aperiodic.sRSResourceTrigger);
          _F1_EQ_CHECK_LONG(f1_srs_resource_set->resourceSetType.choice.aperiodic.slotoffset,
                            srs_resource_set->resourceSetType.choice.aperiodic.slotoffset);
          break;
        default:
          AssertFatal(false, "illegal resource set type %d\n", srs_resource_set->resourceSetType.present);
          break;
      }
    }
  }

  // optional: posSRSResourceSet_List
  if ((f1_sRSConfig->posSRSResourceSet_List == NULL) != (sRSConfig->posSRSResourceSet_List == NULL)) {
    return false;
  }
  if (sRSConfig->posSRSResourceSet_List) {
    f1ap_pos_srs_resource_set_list_t *pos_srs_resource_set_list = sRSConfig->posSRSResourceSet_List;
    f1ap_pos_srs_resource_set_list_t *f1_pos_srs_resource_set_list = f1_sRSConfig->posSRSResourceSet_List;
    uint32_t pos_srs_resource_set_list_length = pos_srs_resource_set_list->pos_srs_resource_set_list_length;
    _F1_EQ_CHECK_INT(f1_pos_srs_resource_set_list->pos_srs_resource_set_list_length, pos_srs_resource_set_list_length);
    for (int i = 0; i < pos_srs_resource_set_list_length; i++) {
      f1ap_pos_srs_resource_set_item_t *pos_srs_resource_set = &pos_srs_resource_set_list->pos_srs_resource_set_item[i];
      f1ap_pos_srs_resource_set_item_t *f1_pos_srs_resource_set = &f1_pos_srs_resource_set_list->pos_srs_resource_set_item[i];
      _F1_EQ_CHECK_INT(f1_pos_srs_resource_set->possrsResourceSetID, pos_srs_resource_set->possrsResourceSetID);
      uint8_t pos_srs_resource_id_list_length = pos_srs_resource_set->possRSResourceID_List.pos_srs_resource_id_list_length;
      _F1_EQ_CHECK_INT(f1_pos_srs_resource_set->possRSResourceID_List.pos_srs_resource_id_list_length,
                       pos_srs_resource_id_list_length);
      for (int j = 0; j < pos_srs_resource_id_list_length; j++) {
        _F1_EQ_CHECK_LONG(f1_pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id[j],
                          pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id[j]);
      }

      _F1_EQ_CHECK_INT(f1_pos_srs_resource_set->posresourceSetType.present, pos_srs_resource_set->posresourceSetType.present);
      switch (pos_srs_resource_set->posresourceSetType.present) {
        case F1AP_POS_RESOURCE_SET_TYPE_PR_NOTHING:
          // nothing to check
          break;
        case F1AP_POS_RESOURCE_SET_TYPE_PR_PERIODIC:
          _F1_EQ_CHECK_INT(f1_pos_srs_resource_set->posresourceSetType.choice.periodic.posperiodicSet,
                           pos_srs_resource_set->posresourceSetType.choice.periodic.posperiodicSet);
          break;
        case F1AP_POS_RESOURCE_SET_TYPE_PR_SEMI_PERSISTENT:
          _F1_EQ_CHECK_INT(f1_pos_srs_resource_set->posresourceSetType.choice.semi_persistent.possemi_persistentSet,
                           pos_srs_resource_set->posresourceSetType.choice.semi_persistent.possemi_persistentSet);
          break;
        case F1AP_POS_RESOURCE_SET_TYPE_PR_APERIODIC:
          _F1_EQ_CHECK_INT(f1_pos_srs_resource_set->posresourceSetType.choice.aperiodic.sRSResourceTrigger_List,
                           pos_srs_resource_set->posresourceSetType.choice.aperiodic.sRSResourceTrigger_List);
          break;
        default:
          AssertFatal(false, "illegal resource set type pos %d\n", pos_srs_resource_set->posresourceSetType.present);
          break;
      }
    }
  }
  return true;
}

static bool eq_srs_carrier_list(f1ap_srs_carrier_list_item_t *f1_srs_carrier_list_item,
                                f1ap_srs_carrier_list_item_t *srs_carrier_list_item)
{
  // pointA
  _F1_EQ_CHECK_INT(f1_srs_carrier_list_item->pointA, srs_carrier_list_item->pointA);

  // Uplink Channel BW-PerSCS-List
  f1ap_uplink_channel_bw_per_scs_list_t *uplink_channel_bw_per_scs_list = &srs_carrier_list_item->uplink_channel_bw_per_scs_list;
  f1ap_uplink_channel_bw_per_scs_list_t *f1_uplink_channel_bw_per_scs_list =
      &f1_srs_carrier_list_item->uplink_channel_bw_per_scs_list;

  uint32_t scs_specific_carrier_list_length = uplink_channel_bw_per_scs_list->scs_specific_carrier_list_length;
  _F1_EQ_CHECK_INT(f1_uplink_channel_bw_per_scs_list->scs_specific_carrier_list_length, scs_specific_carrier_list_length);
  for (int i = 0; i < scs_specific_carrier_list_length; i++) {
    f1ap_scs_specific_carrier_t *scs_specific_carrier = &uplink_channel_bw_per_scs_list->scs_specific_carrier[i];
    f1ap_scs_specific_carrier_t *f1_scs_specific_carrier = &f1_uplink_channel_bw_per_scs_list->scs_specific_carrier[i];
    // offset to carrier
    _F1_EQ_CHECK_INT(f1_scs_specific_carrier->offsetToCarrier, scs_specific_carrier->offsetToCarrier);
    // subcarrier spacing
    _F1_EQ_CHECK_INT(f1_scs_specific_carrier->subcarrierSpacing, scs_specific_carrier->subcarrierSpacing);
    // carrier bandwidth
    _F1_EQ_CHECK_INT(f1_scs_specific_carrier->carrierBandwidth, scs_specific_carrier->carrierBandwidth);
  }

  // Active UL BWP
  f1ap_active_ul_bwp_t *f1_active_ul_bwp = &f1_srs_carrier_list_item->active_ul_bwp;
  f1ap_active_ul_bwp_t *active_ul_bwp = &srs_carrier_list_item->active_ul_bwp;

  // location and bandwidth
  _F1_EQ_CHECK_INT(f1_active_ul_bwp->locationAndBandwidth, active_ul_bwp->locationAndBandwidth);
  // subcarrier spacing
  _F1_EQ_CHECK_INT(f1_active_ul_bwp->subcarrierSpacing, active_ul_bwp->subcarrierSpacing);

  // cyclic prefix
  _F1_EQ_CHECK_INT(f1_active_ul_bwp->cyclicPrefix, active_ul_bwp->cyclicPrefix);

  // Tx Direct Current Location
  _F1_EQ_CHECK_INT(f1_active_ul_bwp->txDirectCurrentLocation, active_ul_bwp->txDirectCurrentLocation);

  // SRS Config
  f1ap_srs_config_t *f1_sRSConfig = &f1_active_ul_bwp->sRSConfig;
  f1ap_srs_config_t *sRSConfig = &active_ul_bwp->sRSConfig;
  _F1_CHECK_EXP(eq_srs_config(f1_sRSConfig, sRSConfig));
  return true;
}

static void encode_f1ap_srstype(F1AP_SRSType_t *f1_srstype, const f1ap_srs_type_t *srs_type)
{
  switch (srs_type->present) {
    case F1AP_SRS_TYPE_PR_NOTHING:
      f1_srstype->present = F1AP_SRSType_PR_NOTHING;
      break;
    case F1AP_SRS_TYPE_PR_SEMIPERSISTENTSRS:
      f1_srstype->present = F1AP_SRSType_PR_semipersistentSRS;
      asn1cCalloc(f1_srstype->choice.semipersistentSRS, sp_srs);
      sp_srs->sRSResourceSetID = srs_type->choice.semipersistentSRS->sRSResourceSetID;
      break;
    case F1AP_SRS_TYPE_PR_APERIODICSRS:
      f1_srstype->present = F1AP_SRSType_PR_aperiodicSRS;
      asn1cCalloc(f1_srstype->choice.aperiodicSRS, ap_srs);
      ap_srs->aperiodic = srs_type->choice.aperiodicSRS->aperiodic;
      break;
    default:
      AssertFatal(false, "unknown SRS type %d\n", srs_type->present);
      break;
  }
}

static bool decode_f1ap_srstype(const F1AP_SRSType_t *srs_type, f1ap_srs_type_t *out)
{
  switch (srs_type->present) {
    case F1AP_SRSType_PR_NOTHING:
      out->present = F1AP_SRS_TYPE_PR_NOTHING;
      break;
    case F1AP_SRSType_PR_semipersistentSRS:
      out->present = F1AP_SRS_TYPE_PR_SEMIPERSISTENTSRS;
      out->choice.semipersistentSRS = calloc_or_fail(1, sizeof(*out->choice.semipersistentSRS));
      out->choice.semipersistentSRS->sRSResourceSetID = srs_type->choice.semipersistentSRS->sRSResourceSetID;
      break;
    case F1AP_SRSType_PR_aperiodicSRS:
      out->present = F1AP_SRS_TYPE_PR_APERIODICSRS;
      out->choice.aperiodicSRS = calloc_or_fail(1, sizeof(*out->choice.aperiodicSRS));
      out->choice.aperiodicSRS->aperiodic = srs_type->choice.aperiodicSRS->aperiodic;
      break;
    default:
      PRINT_ERROR("received illegal SRS type %d\n", srs_type->present);
      return false;
      break;
  }
  return true;
}

static void encode_f1ap_abort_transmission(F1AP_AbortTransmission_t *f1_abort_tx, const f1ap_abort_transmission_t *abort_tx)
{
  switch (abort_tx->present) {
    case F1AP_ABORT_TRANSMISSION_PR_NOTHING:
      f1_abort_tx->present = F1AP_AbortTransmission_PR_NOTHING;
      break;
    case F1AP_ABORT_TRANSMISSION_PR_SRSRESOURCESETID:
      f1_abort_tx->present = F1AP_AbortTransmission_PR_sRSResourceSetID;
      f1_abort_tx->choice.sRSResourceSetID = abort_tx->choice.sRSResourceSetID;
      break;
    case F1AP_ABORT_TRANSMISSION_PR_RELEASEALL:
      f1_abort_tx->present = F1AP_AbortTransmission_PR_releaseALL;
      break;
    default:
      AssertFatal(false, "unknown Abort Transmission %d\n", abort_tx->present);
      break;
  }
}

static bool decode_f1ap_abort_transmission(const F1AP_AbortTransmission_t *f1_abort_tx, f1ap_abort_transmission_t *out)
{
  switch (f1_abort_tx->present) {
    case F1AP_AbortTransmission_PR_NOTHING:
      out->present = F1AP_ABORT_TRANSMISSION_PR_NOTHING;
      break;
    case F1AP_AbortTransmission_PR_sRSResourceSetID:
      out->present = F1AP_ABORT_TRANSMISSION_PR_SRSRESOURCESETID;
      out->choice.sRSResourceSetID = f1_abort_tx->choice.sRSResourceSetID;
      break;
    case F1AP_AbortTransmission_PR_releaseALL:
      out->present = F1AP_ABORT_TRANSMISSION_PR_RELEASEALL;
      out->choice.releaseALL = true;
      break;
    default:
      PRINT_ERROR("received illegal Abort Transmission %d\n", f1_abort_tx->present);
      return false;
      break;
  }
  return true;
}

static void encode_geographical_coordinates(F1AP_GeographicalCoordinates_t *out, f1ap_geographical_coordinates_t *in)
{
  F1AP_TRPPositionDefinitionType_t *f1_trp_pos_def_type = &out->tRPPositionDefinitionType;
  f1ap_trp_position_definition_type_t *trp_pos_def_type = &in->tRPPositionDefinitionType;
  switch (trp_pos_def_type->present) {
    case F1AP_TRP_POSITION_DEFINITION_TYPE_PR_NOTHING:
      f1_trp_pos_def_type->present = F1AP_TRPPositionDefinitionType_PR_NOTHING;
      break;
    case F1AP_TRP_POSITION_DEFINITION_TYPE_PR_DIRECT:
      f1_trp_pos_def_type->present = F1AP_TRPPositionDefinitionType_PR_direct;
      asn1cCalloc(f1_trp_pos_def_type->choice.direct, f1_direct);
      f1ap_trp_position_direct_t *direct = &trp_pos_def_type->choice.direct;

      if (direct->accuracy.present == F1AP_TRP_POSITION_DIRECT_ACCURACY_PR_TRPPOSITION) {
        f1_direct->accuracy.present = F1AP_TRPPositionDirectAccuracy_PR_tRPPosition;
        f1ap_access_point_position_t *trp_pos = &direct->accuracy.choice.tRPPosition;
        F1AP_AccessPointPosition_t *f1_trp_pos = f1_direct->accuracy.choice.tRPPosition;
        f1_trp_pos->latitudeSign = trp_pos->latitudeSign;
        f1_trp_pos->latitude = trp_pos->latitude;
        f1_trp_pos->longitude = trp_pos->longitude;
        f1_trp_pos->directionOfAltitude = trp_pos->directionOfAltitude;
        f1_trp_pos->altitude = trp_pos->altitude;
        f1_trp_pos->uncertaintySemi_major = trp_pos->uncertaintySemi_major;
        f1_trp_pos->uncertaintySemi_minor = trp_pos->uncertaintySemi_minor;
        f1_trp_pos->orientationOfMajorAxis = trp_pos->orientationOfMajorAxis;
        f1_trp_pos->uncertaintyAltitude = trp_pos->uncertaintyAltitude;
        f1_trp_pos->confidence = trp_pos->confidence;
      } else if (direct->accuracy.present == F1AP_TRP_POSITION_DIRECT_ACCURACY_PR_TRPHAPOSITION) {
        f1_direct->accuracy.present = F1AP_TRPPositionDirectAccuracy_PR_tRPHAposition;
        f1ap_ngran_high_accuracy_access_point_position_t *trp_ha_pos = &direct->accuracy.choice.tRPHAposition;
        F1AP_NGRANHighAccuracyAccessPointPosition_t *f1_trp_ha_pos = f1_direct->accuracy.choice.tRPHAposition;
        f1_trp_ha_pos->latitude = trp_ha_pos->latitude;
        f1_trp_ha_pos->longitude = trp_ha_pos->longitude;
        f1_trp_ha_pos->altitude = trp_ha_pos->altitude;
        f1_trp_ha_pos->uncertaintySemi_major = trp_ha_pos->uncertaintySemi_major;
        f1_trp_ha_pos->uncertaintySemi_minor = trp_ha_pos->uncertaintySemi_minor;
        f1_trp_ha_pos->orientationOfMajorAxis = trp_ha_pos->orientationOfMajorAxis;
        f1_trp_ha_pos->horizontalConfidence = trp_ha_pos->horizontalConfidence;
        f1_trp_ha_pos->uncertaintyAltitude = trp_ha_pos->uncertaintyAltitude;
        f1_trp_ha_pos->verticalConfidence = trp_ha_pos->verticalConfidence;
      } else {
        AssertFatal(false, "illegal direct accuracy entry %d\n", direct->accuracy.present);
      }
      break;
    case F1AP_TRP_POSITION_DEFINITION_TYPE_PR_REFERENCED:
      f1_trp_pos_def_type->present = F1AP_TRPPositionDefinitionType_PR_referenced;
      asn1cCalloc(f1_trp_pos_def_type->choice.referenced, f1_referenced);
      f1ap_trp_position_referenced_t *referenced = &trp_pos_def_type->choice.referenced;
      F1AP_ReferencePoint_t *f1_referencePoint = &f1_referenced->referencePoint;
      f1ap_reference_point_t *referencePoint = &referenced->referencePoint;

      if (referencePoint->present == F1AP_REFERENCE_POINT_PR_COORDINATEID) {
        f1_referencePoint->present = F1AP_ReferencePoint_PR_coordinateID;
        f1_referencePoint->choice.coordinateID = referencePoint->choice.coordinateID;
      } else if (referencePoint->present == F1AP_REFERENCE_POINT_PR_REFERENCEPOINTCOORDINATE) {
        f1_referencePoint->present = F1AP_ReferencePoint_PR_referencePointCoordinate;
        f1ap_access_point_position_t *referencePointCoordinate = &referencePoint->choice.referencePointCoordinate;
        asn1cCalloc(f1_referencePoint->choice.referencePointCoordinate, f1_referencePointCoordinate);
        f1_referencePointCoordinate->latitudeSign = referencePointCoordinate->latitudeSign;
        f1_referencePointCoordinate->latitude = referencePointCoordinate->latitude;
        f1_referencePointCoordinate->longitude = referencePointCoordinate->longitude;
        f1_referencePointCoordinate->directionOfAltitude = referencePointCoordinate->directionOfAltitude;
        f1_referencePointCoordinate->altitude = referencePointCoordinate->altitude;
        f1_referencePointCoordinate->uncertaintySemi_major = referencePointCoordinate->uncertaintySemi_major;
        f1_referencePointCoordinate->uncertaintySemi_minor = referencePointCoordinate->uncertaintySemi_minor;
        f1_referencePointCoordinate->orientationOfMajorAxis = referencePointCoordinate->orientationOfMajorAxis;
        f1_referencePointCoordinate->uncertaintyAltitude = referencePointCoordinate->uncertaintyAltitude;
        f1_referencePointCoordinate->confidence = referencePointCoordinate->confidence;
      } else if (referencePoint->present == F1AP_REFERENCE_POINT_PR_REFERENCEPOINTCOORDINATEHA) {
        f1_referencePoint->present = F1AP_ReferencePoint_PR_referencePointCoordinateHA;
        f1ap_ngran_high_accuracy_access_point_position_t *referencePointCoordinateHA =
            &referencePoint->choice.referencePointCoordinateHA;
        asn1cCalloc(f1_referencePoint->choice.referencePointCoordinateHA, f1_referencePointCoordinateHA);
        f1_referencePointCoordinateHA->latitude = referencePointCoordinateHA->latitude;
        f1_referencePointCoordinateHA->longitude = referencePointCoordinateHA->longitude;
        f1_referencePointCoordinateHA->altitude = referencePointCoordinateHA->altitude;
        f1_referencePointCoordinateHA->uncertaintySemi_major = referencePointCoordinateHA->uncertaintySemi_major;
        f1_referencePointCoordinateHA->uncertaintySemi_minor = referencePointCoordinateHA->uncertaintySemi_minor;
        f1_referencePointCoordinateHA->orientationOfMajorAxis = referencePointCoordinateHA->orientationOfMajorAxis;
        f1_referencePointCoordinateHA->horizontalConfidence = referencePointCoordinateHA->horizontalConfidence;
        f1_referencePointCoordinateHA->uncertaintyAltitude = referencePointCoordinateHA->uncertaintyAltitude;
        f1_referencePointCoordinateHA->verticalConfidence = referencePointCoordinateHA->verticalConfidence;
      } else {
        AssertFatal(false, "illegal reference point entry %d\n", referencePoint->present);
      }

      F1AP_TRPReferencePointType_t *f1_referencePointType = &f1_referenced->referencePointType;
      f1ap_trp_reference_point_type_t *referencePointType = &referenced->referencePointType;

      if (referencePointType->present == F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_GEODETIC) {
        f1_referencePointType->present = F1AP_TRPReferencePointType_PR_tRPPositionRelativeGeodetic;
        asn1cCalloc(f1_referencePointType->choice.tRPPositionRelativeGeodetic, f1_tRPPositionRelativeGeodetic);
        f1ap_relative_geodetic_location_t *tRPPositionRelativeGeodetic = &referencePointType->choice.tRPPositionRelativeGeodetic;
        f1_tRPPositionRelativeGeodetic->milli_Arc_SecondUnits = tRPPositionRelativeGeodetic->milli_Arc_SecondUnits;
        f1_tRPPositionRelativeGeodetic->heightUnits = tRPPositionRelativeGeodetic->heightUnits;
        f1_tRPPositionRelativeGeodetic->deltaLatitude = tRPPositionRelativeGeodetic->deltaLatitude;
        f1_tRPPositionRelativeGeodetic->deltaLongitude = tRPPositionRelativeGeodetic->deltaLongitude;
        f1_tRPPositionRelativeGeodetic->deltaHeight = tRPPositionRelativeGeodetic->deltaHeight;

        F1AP_LocationUncertainty_t *f1_locationUncertainty = &f1_tRPPositionRelativeGeodetic->locationUncertainty;
        f1ap_location_uncertainty_t *locationUncertainty = &tRPPositionRelativeGeodetic->locationUncertainty;
        f1_locationUncertainty->horizontalUncertainty = locationUncertainty->horizontalUncertainty;
        f1_locationUncertainty->horizontalConfidence = locationUncertainty->horizontalConfidence;
        f1_locationUncertainty->verticalUncertainty = locationUncertainty->verticalUncertainty;
        f1_locationUncertainty->verticalConfidence = locationUncertainty->verticalConfidence;
      } else if (referencePointType->present == F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_CARTESIAN) {
        f1_referencePointType->present = F1AP_TRPReferencePointType_PR_tRPPositionRelativeCartesian;
        asn1cCalloc(f1_referencePointType->choice.tRPPositionRelativeCartesian, f1_tRPPositionRelativeCartesian);
        f1ap_relative_cartesian_location_t *tRPPositionRelativeCartesian = &referencePointType->choice.tRPPositionRelativeCartesian;
        f1_tRPPositionRelativeCartesian->xYZunit = tRPPositionRelativeCartesian->xYZunit;
        f1_tRPPositionRelativeCartesian->xvalue = tRPPositionRelativeCartesian->xvalue;
        f1_tRPPositionRelativeCartesian->yvalue = tRPPositionRelativeCartesian->yvalue;
        f1_tRPPositionRelativeCartesian->zvalue = tRPPositionRelativeCartesian->zvalue;

        F1AP_LocationUncertainty_t *f1_locationUncertainty = &f1_tRPPositionRelativeCartesian->locationUncertainty;
        f1ap_location_uncertainty_t *locationUncertainty = &tRPPositionRelativeCartesian->locationUncertainty;
        f1_locationUncertainty->horizontalUncertainty = locationUncertainty->horizontalUncertainty;
        f1_locationUncertainty->horizontalConfidence = locationUncertainty->horizontalConfidence;
        f1_locationUncertainty->verticalUncertainty = locationUncertainty->verticalUncertainty;
        f1_locationUncertainty->verticalConfidence = locationUncertainty->verticalConfidence;
      } else {
        AssertFatal(false, "illegal trp reference point type entry %d\n", referencePoint->present);
      }
      break;
    default:
      AssertFatal(false, "illegal Geographical Coordinates entry\n");
      break;
  }
}

static bool decode_geographical_coordinates(F1AP_GeographicalCoordinates_t *in, f1ap_geographical_coordinates_t *out)
{
  F1AP_TRPPositionDefinitionType_t *f1_trp_pos_def_type = &in->tRPPositionDefinitionType;
  f1ap_trp_position_definition_type_t *trp_pos_def_type = &out->tRPPositionDefinitionType;
  switch (f1_trp_pos_def_type->present) {
    case F1AP_TRPPositionDefinitionType_PR_NOTHING:
      trp_pos_def_type->present = F1AP_TRP_POSITION_DEFINITION_TYPE_PR_NOTHING;
      break;
    case F1AP_TRPPositionDefinitionType_PR_direct:
      trp_pos_def_type->present = F1AP_TRP_POSITION_DEFINITION_TYPE_PR_DIRECT;
      F1AP_TRPPositionDirect_t *f1_direct = f1_trp_pos_def_type->choice.direct;
      f1ap_trp_position_direct_t *direct = &trp_pos_def_type->choice.direct;

      if (f1_direct->accuracy.present == F1AP_TRPPositionDirectAccuracy_PR_tRPPosition) {
        direct->accuracy.present = F1AP_TRP_POSITION_DIRECT_ACCURACY_PR_TRPPOSITION;
        f1ap_access_point_position_t *trp_pos = &direct->accuracy.choice.tRPPosition;
        F1AP_AccessPointPosition_t *f1_trp_pos = f1_direct->accuracy.choice.tRPPosition;
        trp_pos->latitudeSign = f1_trp_pos->latitudeSign;
        trp_pos->latitude = f1_trp_pos->latitude;
        trp_pos->longitude = f1_trp_pos->longitude;
        trp_pos->directionOfAltitude = f1_trp_pos->directionOfAltitude;
        trp_pos->altitude = f1_trp_pos->altitude;
        trp_pos->uncertaintySemi_major = f1_trp_pos->uncertaintySemi_major;
        trp_pos->uncertaintySemi_minor = f1_trp_pos->uncertaintySemi_minor;
        trp_pos->orientationOfMajorAxis = f1_trp_pos->orientationOfMajorAxis;
        trp_pos->uncertaintyAltitude = f1_trp_pos->uncertaintyAltitude;
        trp_pos->confidence = f1_trp_pos->confidence;
      } else if (f1_direct->accuracy.present == F1AP_TRPPositionDirectAccuracy_PR_tRPHAposition) {
        direct->accuracy.present = F1AP_TRP_POSITION_DIRECT_ACCURACY_PR_TRPHAPOSITION;
        f1ap_ngran_high_accuracy_access_point_position_t *trp_ha_pos = &direct->accuracy.choice.tRPHAposition;
        F1AP_NGRANHighAccuracyAccessPointPosition_t *f1_trp_ha_pos = f1_direct->accuracy.choice.tRPHAposition;
        trp_ha_pos->latitude = f1_trp_ha_pos->latitude;
        trp_ha_pos->longitude = f1_trp_ha_pos->longitude;
        trp_ha_pos->altitude = f1_trp_ha_pos->altitude;
        trp_ha_pos->uncertaintySemi_major = f1_trp_ha_pos->uncertaintySemi_major;
        trp_ha_pos->uncertaintySemi_minor = f1_trp_ha_pos->uncertaintySemi_minor;
        trp_ha_pos->orientationOfMajorAxis = f1_trp_ha_pos->orientationOfMajorAxis;
        trp_ha_pos->horizontalConfidence = f1_trp_ha_pos->horizontalConfidence;
        trp_ha_pos->uncertaintyAltitude = f1_trp_ha_pos->uncertaintyAltitude;
        trp_ha_pos->verticalConfidence = f1_trp_ha_pos->verticalConfidence;
      } else {
        AssertFatal(false, "illegal direct accuracy entry %d\n", direct->accuracy.present);
        return false;
      }
      break;
    case F1AP_TRPPositionDefinitionType_PR_referenced:
      trp_pos_def_type->present = F1AP_TRP_POSITION_DEFINITION_TYPE_PR_REFERENCED;
      F1AP_TRPPositionReferenced_t *f1_referenced = f1_trp_pos_def_type->choice.referenced;
      f1ap_trp_position_referenced_t *referenced = &trp_pos_def_type->choice.referenced;
      F1AP_ReferencePoint_t *f1_referencePoint = &f1_referenced->referencePoint;
      f1ap_reference_point_t *referencePoint = &referenced->referencePoint;

      if (f1_referencePoint->present == F1AP_ReferencePoint_PR_coordinateID) {
        referencePoint->present = F1AP_REFERENCE_POINT_PR_COORDINATEID;
        referencePoint->choice.coordinateID = f1_referencePoint->choice.coordinateID;
      } else if (f1_referencePoint->present == F1AP_ReferencePoint_PR_referencePointCoordinate) {
        referencePoint->present = F1AP_REFERENCE_POINT_PR_REFERENCEPOINTCOORDINATE;
        f1ap_access_point_position_t *referencePointCoordinate = &referencePoint->choice.referencePointCoordinate;
        F1AP_AccessPointPosition_t *f1_referencePointCoordinate = f1_referencePoint->choice.referencePointCoordinate;
        referencePointCoordinate->latitudeSign = f1_referencePointCoordinate->latitudeSign;
        referencePointCoordinate->latitude = f1_referencePointCoordinate->latitude;
        referencePointCoordinate->longitude = f1_referencePointCoordinate->longitude;
        referencePointCoordinate->directionOfAltitude = f1_referencePointCoordinate->directionOfAltitude;
        referencePointCoordinate->altitude = f1_referencePointCoordinate->altitude;
        referencePointCoordinate->uncertaintySemi_major = f1_referencePointCoordinate->uncertaintySemi_major;
        referencePointCoordinate->uncertaintySemi_minor = f1_referencePointCoordinate->uncertaintySemi_minor;
        referencePointCoordinate->orientationOfMajorAxis = f1_referencePointCoordinate->orientationOfMajorAxis;
        referencePointCoordinate->uncertaintyAltitude = f1_referencePointCoordinate->uncertaintyAltitude;
        referencePointCoordinate->confidence = f1_referencePointCoordinate->confidence;
      } else if (f1_referencePoint->present == F1AP_ReferencePoint_PR_referencePointCoordinateHA) {
        referencePoint->present = F1AP_REFERENCE_POINT_PR_REFERENCEPOINTCOORDINATEHA;
        f1ap_ngran_high_accuracy_access_point_position_t *referencePointCoordinateHA =
            &referencePoint->choice.referencePointCoordinateHA;
        F1AP_NGRANHighAccuracyAccessPointPosition_t *f1_referencePointCoordinateHA =
            f1_referencePoint->choice.referencePointCoordinateHA;
        referencePointCoordinateHA->latitude = f1_referencePointCoordinateHA->latitude;
        referencePointCoordinateHA->longitude = f1_referencePointCoordinateHA->longitude;
        referencePointCoordinateHA->altitude = f1_referencePointCoordinateHA->altitude;
        referencePointCoordinateHA->uncertaintySemi_major = f1_referencePointCoordinateHA->uncertaintySemi_major;
        referencePointCoordinateHA->uncertaintySemi_minor = f1_referencePointCoordinateHA->uncertaintySemi_minor;
        referencePointCoordinateHA->orientationOfMajorAxis = f1_referencePointCoordinateHA->orientationOfMajorAxis;
        referencePointCoordinateHA->horizontalConfidence = f1_referencePointCoordinateHA->horizontalConfidence;
        referencePointCoordinateHA->uncertaintyAltitude = f1_referencePointCoordinateHA->uncertaintyAltitude;
        referencePointCoordinateHA->verticalConfidence = f1_referencePointCoordinateHA->verticalConfidence;
      } else {
        AssertFatal(false, "illegal reference point entry %d\n", referencePoint->present);
        return false;
      }

      F1AP_TRPReferencePointType_t *f1_referencePointType = &f1_referenced->referencePointType;
      f1ap_trp_reference_point_type_t *referencePointType = &referenced->referencePointType;

      if (f1_referencePointType->present == F1AP_TRPReferencePointType_PR_tRPPositionRelativeGeodetic) {
        referencePointType->present = F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_GEODETIC;
        F1AP_RelativeGeodeticLocation_t *f1_tRPPositionRelativeGeodetic = f1_referencePointType->choice.tRPPositionRelativeGeodetic;
        f1ap_relative_geodetic_location_t *tRPPositionRelativeGeodetic = &referencePointType->choice.tRPPositionRelativeGeodetic;
        tRPPositionRelativeGeodetic->milli_Arc_SecondUnits = f1_tRPPositionRelativeGeodetic->milli_Arc_SecondUnits;
        tRPPositionRelativeGeodetic->heightUnits = f1_tRPPositionRelativeGeodetic->heightUnits;
        tRPPositionRelativeGeodetic->deltaLatitude = f1_tRPPositionRelativeGeodetic->deltaLatitude;
        tRPPositionRelativeGeodetic->deltaLongitude = f1_tRPPositionRelativeGeodetic->deltaLongitude;
        tRPPositionRelativeGeodetic->deltaHeight = f1_tRPPositionRelativeGeodetic->deltaHeight;

        F1AP_LocationUncertainty_t *f1_locationUncertainty = &f1_tRPPositionRelativeGeodetic->locationUncertainty;
        f1ap_location_uncertainty_t *locationUncertainty = &tRPPositionRelativeGeodetic->locationUncertainty;
        locationUncertainty->horizontalUncertainty = f1_locationUncertainty->horizontalUncertainty;
        locationUncertainty->horizontalConfidence = f1_locationUncertainty->horizontalConfidence;
        locationUncertainty->verticalUncertainty = f1_locationUncertainty->verticalUncertainty;
        locationUncertainty->verticalConfidence = f1_locationUncertainty->verticalConfidence;
      } else if (f1_referencePointType->present == F1AP_TRPReferencePointType_PR_tRPPositionRelativeCartesian) {
        referencePointType->present = F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_CARTESIAN;
        F1AP_RelativeCartesianLocation_t *f1_tRPPositionRelativeCartesian =
            f1_referencePointType->choice.tRPPositionRelativeCartesian;
        f1ap_relative_cartesian_location_t *tRPPositionRelativeCartesian = &referencePointType->choice.tRPPositionRelativeCartesian;
        tRPPositionRelativeCartesian->xYZunit = f1_tRPPositionRelativeCartesian->xYZunit;
        tRPPositionRelativeCartesian->xvalue = f1_tRPPositionRelativeCartesian->xvalue;
        tRPPositionRelativeCartesian->yvalue = f1_tRPPositionRelativeCartesian->yvalue;
        tRPPositionRelativeCartesian->zvalue = f1_tRPPositionRelativeCartesian->zvalue;

        F1AP_LocationUncertainty_t *f1_locationUncertainty = &f1_tRPPositionRelativeCartesian->locationUncertainty;
        f1ap_location_uncertainty_t *locationUncertainty = &tRPPositionRelativeCartesian->locationUncertainty;
        locationUncertainty->horizontalUncertainty = f1_locationUncertainty->horizontalUncertainty;
        locationUncertainty->horizontalConfidence = f1_locationUncertainty->horizontalConfidence;
        locationUncertainty->verticalUncertainty = f1_locationUncertainty->verticalUncertainty;
        locationUncertainty->verticalConfidence = f1_locationUncertainty->verticalConfidence;
      } else {
        AssertFatal(false, "illegal trp reference point type entry %d\n", referencePoint->present);
        return false;
      }
      break;
    default:
      AssertFatal(false, "illegal Geographical Coordinates entry\n");
      return false;
      break;
  }
  return true;
}

static bool cp_geographical_coordinates(f1ap_geographical_coordinates_t *in, f1ap_geographical_coordinates_t *out)
{
  f1ap_trp_position_definition_type_t *f1_trp_pos_def_type = &in->tRPPositionDefinitionType;
  f1ap_trp_position_definition_type_t *trp_pos_def_type = &out->tRPPositionDefinitionType;
  switch (f1_trp_pos_def_type->present) {
    case F1AP_TRP_POSITION_DEFINITION_TYPE_PR_NOTHING:
      trp_pos_def_type->present = F1AP_TRP_POSITION_DEFINITION_TYPE_PR_NOTHING;
      break;
    case F1AP_TRP_POSITION_DEFINITION_TYPE_PR_DIRECT:
      trp_pos_def_type->present = F1AP_TRP_POSITION_DEFINITION_TYPE_PR_DIRECT;
      f1ap_trp_position_direct_t *f1_direct = &f1_trp_pos_def_type->choice.direct;
      f1ap_trp_position_direct_t *direct = &trp_pos_def_type->choice.direct;

      if (f1_direct->accuracy.present == F1AP_TRP_POSITION_DIRECT_ACCURACY_PR_TRPPOSITION) {
        direct->accuracy.present = F1AP_TRP_POSITION_DIRECT_ACCURACY_PR_TRPPOSITION;
        f1ap_access_point_position_t *trp_pos = &direct->accuracy.choice.tRPPosition;
        f1ap_access_point_position_t *f1_trp_pos = &f1_direct->accuracy.choice.tRPPosition;
        trp_pos->latitudeSign = f1_trp_pos->latitudeSign;
        trp_pos->latitude = f1_trp_pos->latitude;
        trp_pos->longitude = f1_trp_pos->longitude;
        trp_pos->directionOfAltitude = f1_trp_pos->directionOfAltitude;
        trp_pos->altitude = f1_trp_pos->altitude;
        trp_pos->uncertaintySemi_major = f1_trp_pos->uncertaintySemi_major;
        trp_pos->uncertaintySemi_minor = f1_trp_pos->uncertaintySemi_minor;
        trp_pos->orientationOfMajorAxis = f1_trp_pos->orientationOfMajorAxis;
        trp_pos->uncertaintyAltitude = f1_trp_pos->uncertaintyAltitude;
        trp_pos->confidence = f1_trp_pos->confidence;
      } else if (f1_direct->accuracy.present == F1AP_TRP_POSITION_DIRECT_ACCURACY_PR_TRPHAPOSITION) {
        direct->accuracy.present = F1AP_TRP_POSITION_DIRECT_ACCURACY_PR_TRPHAPOSITION;
        f1ap_ngran_high_accuracy_access_point_position_t *trp_ha_pos = &direct->accuracy.choice.tRPHAposition;
        f1ap_ngran_high_accuracy_access_point_position_t *f1_trp_ha_pos = &f1_direct->accuracy.choice.tRPHAposition;
        trp_ha_pos->latitude = f1_trp_ha_pos->latitude;
        trp_ha_pos->longitude = f1_trp_ha_pos->longitude;
        trp_ha_pos->altitude = f1_trp_ha_pos->altitude;
        trp_ha_pos->uncertaintySemi_major = f1_trp_ha_pos->uncertaintySemi_major;
        trp_ha_pos->uncertaintySemi_minor = f1_trp_ha_pos->uncertaintySemi_minor;
        trp_ha_pos->orientationOfMajorAxis = f1_trp_ha_pos->orientationOfMajorAxis;
        trp_ha_pos->horizontalConfidence = f1_trp_ha_pos->horizontalConfidence;
        trp_ha_pos->uncertaintyAltitude = f1_trp_ha_pos->uncertaintyAltitude;
        trp_ha_pos->verticalConfidence = f1_trp_ha_pos->verticalConfidence;
      } else {
        AssertFatal(false, "illegal direct accuracy entry %d\n", direct->accuracy.present);
        return false;
      }
      break;
    case F1AP_TRP_POSITION_DEFINITION_TYPE_PR_REFERENCED:
      trp_pos_def_type->present = F1AP_TRP_POSITION_DEFINITION_TYPE_PR_REFERENCED;
      f1ap_trp_position_referenced_t *f1_referenced = &f1_trp_pos_def_type->choice.referenced;
      f1ap_trp_position_referenced_t *referenced = &trp_pos_def_type->choice.referenced;
      f1ap_reference_point_t *f1_referencePoint = &f1_referenced->referencePoint;
      f1ap_reference_point_t *referencePoint = &referenced->referencePoint;

      if (f1_referencePoint->present == F1AP_REFERENCE_POINT_PR_COORDINATEID) {
        referencePoint->present = F1AP_REFERENCE_POINT_PR_COORDINATEID;
        referencePoint->choice.coordinateID = f1_referencePoint->choice.coordinateID;
      } else if (f1_referencePoint->present == F1AP_REFERENCE_POINT_PR_REFERENCEPOINTCOORDINATE) {
        referencePoint->present = F1AP_REFERENCE_POINT_PR_REFERENCEPOINTCOORDINATE;
        f1ap_access_point_position_t *referencePointCoordinate = &referencePoint->choice.referencePointCoordinate;
        f1ap_access_point_position_t *f1_referencePointCoordinate = &f1_referencePoint->choice.referencePointCoordinate;
        referencePointCoordinate->latitudeSign = f1_referencePointCoordinate->latitudeSign;
        referencePointCoordinate->latitude = f1_referencePointCoordinate->latitude;
        referencePointCoordinate->longitude = f1_referencePointCoordinate->longitude;
        referencePointCoordinate->directionOfAltitude = f1_referencePointCoordinate->directionOfAltitude;
        referencePointCoordinate->altitude = f1_referencePointCoordinate->altitude;
        referencePointCoordinate->uncertaintySemi_major = f1_referencePointCoordinate->uncertaintySemi_major;
        referencePointCoordinate->uncertaintySemi_minor = f1_referencePointCoordinate->uncertaintySemi_minor;
        referencePointCoordinate->orientationOfMajorAxis = f1_referencePointCoordinate->orientationOfMajorAxis;
        referencePointCoordinate->uncertaintyAltitude = f1_referencePointCoordinate->uncertaintyAltitude;
        referencePointCoordinate->confidence = f1_referencePointCoordinate->confidence;
      } else if (f1_referencePoint->present == F1AP_REFERENCE_POINT_PR_REFERENCEPOINTCOORDINATEHA) {
        referencePoint->present = F1AP_REFERENCE_POINT_PR_REFERENCEPOINTCOORDINATEHA;
        f1ap_ngran_high_accuracy_access_point_position_t *referencePointCoordinateHA =
            &referencePoint->choice.referencePointCoordinateHA;
        f1ap_ngran_high_accuracy_access_point_position_t *f1_referencePointCoordinateHA =
            &f1_referencePoint->choice.referencePointCoordinateHA;
        referencePointCoordinateHA->latitude = f1_referencePointCoordinateHA->latitude;
        referencePointCoordinateHA->longitude = f1_referencePointCoordinateHA->longitude;
        referencePointCoordinateHA->altitude = f1_referencePointCoordinateHA->altitude;
        referencePointCoordinateHA->uncertaintySemi_major = f1_referencePointCoordinateHA->uncertaintySemi_major;
        referencePointCoordinateHA->uncertaintySemi_minor = f1_referencePointCoordinateHA->uncertaintySemi_minor;
        referencePointCoordinateHA->orientationOfMajorAxis = f1_referencePointCoordinateHA->orientationOfMajorAxis;
        referencePointCoordinateHA->horizontalConfidence = f1_referencePointCoordinateHA->horizontalConfidence;
        referencePointCoordinateHA->uncertaintyAltitude = f1_referencePointCoordinateHA->uncertaintyAltitude;
        referencePointCoordinateHA->verticalConfidence = f1_referencePointCoordinateHA->verticalConfidence;
      } else {
        AssertFatal(false, "illegal reference point entry %d\n", referencePoint->present);
        return false;
      }

      f1ap_trp_reference_point_type_t *f1_referencePointType = &f1_referenced->referencePointType;
      f1ap_trp_reference_point_type_t *referencePointType = &referenced->referencePointType;

      if (f1_referencePointType->present == F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_GEODETIC) {
        referencePointType->present = F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_GEODETIC;
        f1ap_relative_geodetic_location_t *f1_tRPPositionRelativeGeodetic =
            &f1_referencePointType->choice.tRPPositionRelativeGeodetic;
        f1ap_relative_geodetic_location_t *tRPPositionRelativeGeodetic = &referencePointType->choice.tRPPositionRelativeGeodetic;
        tRPPositionRelativeGeodetic->milli_Arc_SecondUnits = f1_tRPPositionRelativeGeodetic->milli_Arc_SecondUnits;
        tRPPositionRelativeGeodetic->heightUnits = f1_tRPPositionRelativeGeodetic->heightUnits;
        tRPPositionRelativeGeodetic->deltaLatitude = f1_tRPPositionRelativeGeodetic->deltaLatitude;
        tRPPositionRelativeGeodetic->deltaLongitude = f1_tRPPositionRelativeGeodetic->deltaLongitude;
        tRPPositionRelativeGeodetic->deltaHeight = f1_tRPPositionRelativeGeodetic->deltaHeight;

        f1ap_location_uncertainty_t *f1_locationUncertainty = &f1_tRPPositionRelativeGeodetic->locationUncertainty;
        f1ap_location_uncertainty_t *locationUncertainty = &tRPPositionRelativeGeodetic->locationUncertainty;
        locationUncertainty->horizontalUncertainty = f1_locationUncertainty->horizontalUncertainty;
        locationUncertainty->horizontalConfidence = f1_locationUncertainty->horizontalConfidence;
        locationUncertainty->verticalUncertainty = f1_locationUncertainty->verticalUncertainty;
        locationUncertainty->verticalConfidence = f1_locationUncertainty->verticalConfidence;
      } else if (f1_referencePointType->present == F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_CARTESIAN) {
        referencePointType->present = F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_CARTESIAN;
        f1ap_relative_cartesian_location_t *f1_tRPPositionRelativeCartesian =
            &f1_referencePointType->choice.tRPPositionRelativeCartesian;
        f1ap_relative_cartesian_location_t *tRPPositionRelativeCartesian = &referencePointType->choice.tRPPositionRelativeCartesian;
        tRPPositionRelativeCartesian->xYZunit = f1_tRPPositionRelativeCartesian->xYZunit;
        tRPPositionRelativeCartesian->xvalue = f1_tRPPositionRelativeCartesian->xvalue;
        tRPPositionRelativeCartesian->yvalue = f1_tRPPositionRelativeCartesian->yvalue;
        tRPPositionRelativeCartesian->zvalue = f1_tRPPositionRelativeCartesian->zvalue;

        f1ap_location_uncertainty_t *f1_locationUncertainty = &f1_tRPPositionRelativeCartesian->locationUncertainty;
        f1ap_location_uncertainty_t *locationUncertainty = &tRPPositionRelativeCartesian->locationUncertainty;
        locationUncertainty->horizontalUncertainty = f1_locationUncertainty->horizontalUncertainty;
        locationUncertainty->horizontalConfidence = f1_locationUncertainty->horizontalConfidence;
        locationUncertainty->verticalUncertainty = f1_locationUncertainty->verticalUncertainty;
        locationUncertainty->verticalConfidence = f1_locationUncertainty->verticalConfidence;
      } else {
        AssertFatal(false, "illegal trp reference point type entry %d\n", referencePoint->present);
        return false;
      }
      break;
    default:
      AssertFatal(false, "illegal Geographical Coordinates entry\n");
      return false;
      break;
  }
  return true;
}

static bool eq_geographical_coordinates(f1ap_geographical_coordinates_t *in, f1ap_geographical_coordinates_t *out)
{
  f1ap_trp_position_definition_type_t *f1_trp_pos_def_type = &in->tRPPositionDefinitionType;
  f1ap_trp_position_definition_type_t *trp_pos_def_type = &out->tRPPositionDefinitionType;
  _F1_EQ_CHECK_INT(f1_trp_pos_def_type->present, trp_pos_def_type->present);
  switch (f1_trp_pos_def_type->present) {
    case F1AP_TRP_POSITION_DEFINITION_TYPE_PR_NOTHING:
      // nothing to check
      break;
    case F1AP_TRP_POSITION_DEFINITION_TYPE_PR_DIRECT: {
      f1ap_trp_position_direct_t *f1_direct = &f1_trp_pos_def_type->choice.direct;
      f1ap_trp_position_direct_t *direct = &trp_pos_def_type->choice.direct;
      _F1_EQ_CHECK_INT(f1_direct->accuracy.present, direct->accuracy.present);

      if (f1_direct->accuracy.present == F1AP_TRP_POSITION_DIRECT_ACCURACY_PR_TRPPOSITION) {
        f1ap_access_point_position_t *trp_pos = &direct->accuracy.choice.tRPPosition;
        f1ap_access_point_position_t *f1_trp_pos = &f1_direct->accuracy.choice.tRPPosition;
        _F1_EQ_CHECK_LONG(trp_pos->latitudeSign, f1_trp_pos->latitudeSign);
        _F1_EQ_CHECK_LONG(trp_pos->latitude, f1_trp_pos->latitude);
        _F1_EQ_CHECK_LONG(trp_pos->longitude, f1_trp_pos->longitude);
        _F1_EQ_CHECK_LONG(trp_pos->directionOfAltitude, f1_trp_pos->directionOfAltitude);
        _F1_EQ_CHECK_LONG(trp_pos->altitude, f1_trp_pos->altitude);
        _F1_EQ_CHECK_LONG(trp_pos->uncertaintySemi_major, f1_trp_pos->uncertaintySemi_major);
        _F1_EQ_CHECK_LONG(trp_pos->uncertaintySemi_minor, f1_trp_pos->uncertaintySemi_minor);
        _F1_EQ_CHECK_LONG(trp_pos->orientationOfMajorAxis, f1_trp_pos->orientationOfMajorAxis);
        _F1_EQ_CHECK_LONG(trp_pos->uncertaintyAltitude, f1_trp_pos->uncertaintyAltitude);
        _F1_EQ_CHECK_LONG(trp_pos->confidence, f1_trp_pos->confidence);
      } else if (f1_direct->accuracy.present == F1AP_TRP_POSITION_DIRECT_ACCURACY_PR_TRPHAPOSITION) {
        f1ap_ngran_high_accuracy_access_point_position_t *trp_ha_pos = &direct->accuracy.choice.tRPHAposition;
        f1ap_ngran_high_accuracy_access_point_position_t *f1_trp_ha_pos = &f1_direct->accuracy.choice.tRPHAposition;
        _F1_EQ_CHECK_LONG(trp_ha_pos->latitude, f1_trp_ha_pos->latitude);
        _F1_EQ_CHECK_LONG(trp_ha_pos->longitude, f1_trp_ha_pos->longitude);
        _F1_EQ_CHECK_LONG(trp_ha_pos->altitude, f1_trp_ha_pos->altitude);
        _F1_EQ_CHECK_LONG(trp_ha_pos->uncertaintySemi_major, f1_trp_ha_pos->uncertaintySemi_major);
        _F1_EQ_CHECK_LONG(trp_ha_pos->uncertaintySemi_minor, f1_trp_ha_pos->uncertaintySemi_minor);
        _F1_EQ_CHECK_LONG(trp_ha_pos->orientationOfMajorAxis, f1_trp_ha_pos->orientationOfMajorAxis);
        _F1_EQ_CHECK_LONG(trp_ha_pos->horizontalConfidence, f1_trp_ha_pos->horizontalConfidence);
        _F1_EQ_CHECK_LONG(trp_ha_pos->uncertaintyAltitude, f1_trp_ha_pos->uncertaintyAltitude);
        _F1_EQ_CHECK_LONG(trp_ha_pos->verticalConfidence, f1_trp_ha_pos->verticalConfidence);
      } else {
        AssertFatal(false, "illegal direct accuracy entry %d\n", direct->accuracy.present);
        return false;
      }
      break;
    }
    case F1AP_TRP_POSITION_DEFINITION_TYPE_PR_REFERENCED: {
      f1ap_trp_position_referenced_t *f1_referenced = &f1_trp_pos_def_type->choice.referenced;
      f1ap_trp_position_referenced_t *referenced = &trp_pos_def_type->choice.referenced;
      f1ap_reference_point_t *f1_referencePoint = &f1_referenced->referencePoint;
      f1ap_reference_point_t *referencePoint = &referenced->referencePoint;
      _F1_EQ_CHECK_INT(f1_referencePoint->present, referencePoint->present);

      if (f1_referencePoint->present == F1AP_REFERENCE_POINT_PR_COORDINATEID) {
        _F1_EQ_CHECK_LONG(referencePoint->choice.coordinateID, f1_referencePoint->choice.coordinateID);
      } else if (f1_referencePoint->present == F1AP_REFERENCE_POINT_PR_REFERENCEPOINTCOORDINATE) {
        f1ap_access_point_position_t *referencePointCoordinate = &referencePoint->choice.referencePointCoordinate;
        f1ap_access_point_position_t *f1_referencePointCoordinate = &f1_referencePoint->choice.referencePointCoordinate;
        _F1_EQ_CHECK_LONG(referencePointCoordinate->latitudeSign, f1_referencePointCoordinate->latitudeSign);
        _F1_EQ_CHECK_LONG(referencePointCoordinate->latitude, f1_referencePointCoordinate->latitude);
        _F1_EQ_CHECK_LONG(referencePointCoordinate->longitude, f1_referencePointCoordinate->longitude);
        _F1_EQ_CHECK_LONG(referencePointCoordinate->directionOfAltitude, f1_referencePointCoordinate->directionOfAltitude);
        _F1_EQ_CHECK_LONG(referencePointCoordinate->altitude, f1_referencePointCoordinate->altitude);
        _F1_EQ_CHECK_LONG(referencePointCoordinate->uncertaintySemi_major, f1_referencePointCoordinate->uncertaintySemi_major);
        _F1_EQ_CHECK_LONG(referencePointCoordinate->uncertaintySemi_minor, f1_referencePointCoordinate->uncertaintySemi_minor);
        _F1_EQ_CHECK_LONG(referencePointCoordinate->orientationOfMajorAxis, f1_referencePointCoordinate->orientationOfMajorAxis);
        _F1_EQ_CHECK_LONG(referencePointCoordinate->uncertaintyAltitude, f1_referencePointCoordinate->uncertaintyAltitude);
        _F1_EQ_CHECK_LONG(referencePointCoordinate->confidence, f1_referencePointCoordinate->confidence);
      } else if (f1_referencePoint->present == F1AP_REFERENCE_POINT_PR_REFERENCEPOINTCOORDINATEHA) {
        f1ap_ngran_high_accuracy_access_point_position_t *referencePointCoordinateHA =
            &referencePoint->choice.referencePointCoordinateHA;
        f1ap_ngran_high_accuracy_access_point_position_t *f1_referencePointCoordinateHA =
            &f1_referencePoint->choice.referencePointCoordinateHA;
        _F1_EQ_CHECK_LONG(referencePointCoordinateHA->latitude, f1_referencePointCoordinateHA->latitude);
        _F1_EQ_CHECK_LONG(referencePointCoordinateHA->longitude, f1_referencePointCoordinateHA->longitude);
        _F1_EQ_CHECK_LONG(referencePointCoordinateHA->altitude, f1_referencePointCoordinateHA->altitude);
        _F1_EQ_CHECK_LONG(referencePointCoordinateHA->uncertaintySemi_major, f1_referencePointCoordinateHA->uncertaintySemi_major);
        _F1_EQ_CHECK_LONG(referencePointCoordinateHA->uncertaintySemi_minor, f1_referencePointCoordinateHA->uncertaintySemi_minor);
        _F1_EQ_CHECK_LONG(referencePointCoordinateHA->orientationOfMajorAxis,
                          f1_referencePointCoordinateHA->orientationOfMajorAxis);
        _F1_EQ_CHECK_LONG(referencePointCoordinateHA->horizontalConfidence, f1_referencePointCoordinateHA->horizontalConfidence);
        _F1_EQ_CHECK_LONG(referencePointCoordinateHA->uncertaintyAltitude, f1_referencePointCoordinateHA->uncertaintyAltitude);
        _F1_EQ_CHECK_LONG(referencePointCoordinateHA->verticalConfidence, f1_referencePointCoordinateHA->verticalConfidence);
      } else {
        AssertFatal(false, "illegal reference point entry %d\n", referencePoint->present);
        return false;
      }

      f1ap_trp_reference_point_type_t *f1_referencePointType = &f1_referenced->referencePointType;
      f1ap_trp_reference_point_type_t *referencePointType = &referenced->referencePointType;

      _F1_EQ_CHECK_INT(f1_referencePointType->present, referencePointType->present);
      if (f1_referencePointType->present == F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_GEODETIC) {
        f1ap_relative_geodetic_location_t *f1_tRPPositionRelativeGeodetic =
            &f1_referencePointType->choice.tRPPositionRelativeGeodetic;
        f1ap_relative_geodetic_location_t *tRPPositionRelativeGeodetic = &referencePointType->choice.tRPPositionRelativeGeodetic;
        _F1_EQ_CHECK_LONG(tRPPositionRelativeGeodetic->milli_Arc_SecondUnits,
                          f1_tRPPositionRelativeGeodetic->milli_Arc_SecondUnits);
        _F1_EQ_CHECK_LONG(tRPPositionRelativeGeodetic->heightUnits, f1_tRPPositionRelativeGeodetic->heightUnits);
        _F1_EQ_CHECK_LONG(tRPPositionRelativeGeodetic->deltaLatitude, f1_tRPPositionRelativeGeodetic->deltaLatitude);
        _F1_EQ_CHECK_LONG(tRPPositionRelativeGeodetic->deltaLongitude, f1_tRPPositionRelativeGeodetic->deltaLongitude);
        _F1_EQ_CHECK_LONG(tRPPositionRelativeGeodetic->deltaHeight, f1_tRPPositionRelativeGeodetic->deltaHeight);

        f1ap_location_uncertainty_t *f1_locationUncertainty = &f1_tRPPositionRelativeGeodetic->locationUncertainty;
        f1ap_location_uncertainty_t *locationUncertainty = &tRPPositionRelativeGeodetic->locationUncertainty;
        _F1_EQ_CHECK_LONG(locationUncertainty->horizontalUncertainty, f1_locationUncertainty->horizontalUncertainty);
        _F1_EQ_CHECK_LONG(locationUncertainty->horizontalConfidence, f1_locationUncertainty->horizontalConfidence);
        _F1_EQ_CHECK_LONG(locationUncertainty->verticalUncertainty, f1_locationUncertainty->verticalUncertainty);
        _F1_EQ_CHECK_LONG(locationUncertainty->verticalConfidence, f1_locationUncertainty->verticalConfidence);
      } else if (f1_referencePointType->present == F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_CARTESIAN) {
        f1ap_relative_cartesian_location_t *f1_tRPPositionRelativeCartesian =
            &f1_referencePointType->choice.tRPPositionRelativeCartesian;
        f1ap_relative_cartesian_location_t *tRPPositionRelativeCartesian = &referencePointType->choice.tRPPositionRelativeCartesian;
        _F1_EQ_CHECK_LONG(tRPPositionRelativeCartesian->xYZunit, f1_tRPPositionRelativeCartesian->xYZunit);
        _F1_EQ_CHECK_LONG(tRPPositionRelativeCartesian->xvalue, f1_tRPPositionRelativeCartesian->xvalue);
        _F1_EQ_CHECK_LONG(tRPPositionRelativeCartesian->yvalue, f1_tRPPositionRelativeCartesian->yvalue);
        _F1_EQ_CHECK_LONG(tRPPositionRelativeCartesian->zvalue, f1_tRPPositionRelativeCartesian->zvalue);

        f1ap_location_uncertainty_t *f1_locationUncertainty = &f1_tRPPositionRelativeCartesian->locationUncertainty;
        f1ap_location_uncertainty_t *locationUncertainty = &tRPPositionRelativeCartesian->locationUncertainty;
        _F1_EQ_CHECK_LONG(locationUncertainty->horizontalUncertainty, f1_locationUncertainty->horizontalUncertainty);
        _F1_EQ_CHECK_LONG(locationUncertainty->horizontalConfidence, f1_locationUncertainty->horizontalConfidence);
        _F1_EQ_CHECK_LONG(locationUncertainty->verticalUncertainty, f1_locationUncertainty->verticalUncertainty);
        _F1_EQ_CHECK_LONG(locationUncertainty->verticalConfidence, f1_locationUncertainty->verticalConfidence);
      } else {
        AssertFatal(false, "illegal trp reference point type entry %d\n", referencePoint->present);
        return false;
      }
      break;
    }
    default:
      AssertFatal(false, "illegal Geographical Coordinates entry\n");
      return false;
      break;
  }
  return true;
}

static void encode_trp_info_type_response_item(F1AP_TRPInformationTypeResponseItem_t *out,
                                               f1ap_trp_information_type_response_item_t *in)
{
  switch (in->present) {
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NOTHING:
      out->present = F1AP_TRPInformationTypeResponseItem_PR_NOTHING;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PCI_NR:
      out->present = F1AP_TRPInformationTypeResponseItem_PR_pCI_NR;
      out->choice.pCI_NR = in->choice.pCI_NR;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NG_RAN_CGI:
      out->present = F1AP_TRPInformationTypeResponseItem_PR_nG_RAN_CGI;
      asn1cCalloc(out->choice.nG_RAN_CGI, nG_RAN_CGI);
      MCC_MNC_TO_PLMNID(in->choice.nG_RAN_CGI.plmn.mcc,
                        in->choice.nG_RAN_CGI.plmn.mnc,
                        in->choice.nG_RAN_CGI.plmn.mnc_digit_length,
                        &(nG_RAN_CGI->pLMN_Identity));
      NR_CELL_ID_TO_BIT_STRING(in->choice.nG_RAN_CGI.nr_cellid, &(nG_RAN_CGI->nRCellIdentity));
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NRARFCN:
      out->present = F1AP_TRPInformationTypeResponseItem_PR_nRARFCN;
      out->choice.nRARFCN = in->choice.nRARFCN;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PRSCONFIGURATION:
      out->present = F1AP_TRPInformationTypeResponseItem_PR_pRSConfiguration;
      AssertFatal(false, "TRP information type response item PRS configuration unsupported\n");
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SSBINFORMATION:
      out->present = F1AP_TRPInformationTypeResponseItem_PR_sSBinformation;
      AssertFatal(false, "TRP information type response item SSB Information unsupported\n");
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SFNINITIALISATIONTIME:
      out->present = F1AP_TRPInformationTypeResponseItem_PR_sFNInitialisationTime;
      AssertFatal(false, "TRP information type response item SFN Initialization Time unsupported\n");
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SPATIALDIRECTIONINFORMATION:
      out->present = F1AP_TRPInformationTypeResponseItem_PR_spatialDirectionInformation;
      AssertFatal(false, "TRP information type response item Spatial Direction Information unsupported\n");
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_GEOGRAPHICALCOORDINATES:
      out->present = F1AP_TRPInformationTypeResponseItem_PR_geographicalCoordinates;
      asn1cCalloc(out->choice.geographicalCoordinates, f1_geo_coord);
      f1ap_geographical_coordinates_t geo_coord = in->choice.geographicalCoordinates;
      encode_geographical_coordinates(f1_geo_coord, &geo_coord);
      break;
    default:
      AssertFatal(false, "received illegal trp information type response item %d\n", in->present);
      break;
  }
}

static bool decode_trp_info_type_response_item(F1AP_TRPInformationTypeResponseItem_t *in,
                                               f1ap_trp_information_type_response_item_t *out)
{
  switch (in->present) {
    case F1AP_TRPInformationTypeResponseItem_PR_NOTHING:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NOTHING;
      break;
    case F1AP_TRPInformationTypeResponseItem_PR_pCI_NR:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PCI_NR;
      out->choice.pCI_NR = in->choice.pCI_NR;
      break;
    case F1AP_TRPInformationTypeResponseItem_PR_nG_RAN_CGI:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NG_RAN_CGI;
      // NR CGI (M)
      PLMNID_TO_MCC_MNC(&(in->choice.nG_RAN_CGI->pLMN_Identity),
                        out->choice.nG_RAN_CGI.plmn.mcc,
                        out->choice.nG_RAN_CGI.plmn.mnc,
                        out->choice.nG_RAN_CGI.plmn.mnc_digit_length);
      // NR Cell Identity (M)
      BIT_STRING_TO_NR_CELL_IDENTITY(&in->choice.nG_RAN_CGI->nRCellIdentity, out->choice.nG_RAN_CGI.nr_cellid);
      break;
    case F1AP_TRPInformationTypeResponseItem_PR_nRARFCN:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NRARFCN;
      out->choice.nRARFCN = in->choice.nRARFCN;
      break;
    case F1AP_TRPInformationTypeResponseItem_PR_pRSConfiguration:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PRSCONFIGURATION;
      PRINT_ERROR("TRP information type response item PRS configuration unsupported\n");
      return false;
      break;
    case F1AP_TRPInformationTypeResponseItem_PR_sSBinformation:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SSBINFORMATION;
      PRINT_ERROR("TRP information type response item SSB Information unsupported\n");
      return false;
      break;
    case F1AP_TRPInformationTypeResponseItem_PR_sFNInitialisationTime:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SFNINITIALISATIONTIME;
      PRINT_ERROR("TRP information type response item SFN Initialization Time unsupported\n");
      return false;
      break;
    case F1AP_TRPInformationTypeResponseItem_PR_spatialDirectionInformation:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SPATIALDIRECTIONINFORMATION;
      PRINT_ERROR("TRP information type response item Spatial Direction Information unsupported\n");
      return false;
      break;
    case F1AP_TRPInformationTypeResponseItem_PR_geographicalCoordinates:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_GEOGRAPHICALCOORDINATES;
      _F1_CHECK_EXP(decode_geographical_coordinates(in->choice.geographicalCoordinates, &out->choice.geographicalCoordinates));
      break;
    default:
      PRINT_ERROR("received illegal trp information type response item %d\n", in->present);
      return false;
      break;
  }
  return true;
}

static bool cp_trp_info_type_response_item(f1ap_trp_information_type_response_item_t *in,
                                           f1ap_trp_information_type_response_item_t *out)
{
  switch (in->present) {
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NOTHING:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NOTHING;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PCI_NR:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PCI_NR;
      out->choice.pCI_NR = in->choice.pCI_NR;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NG_RAN_CGI:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NG_RAN_CGI;
      out->choice.nG_RAN_CGI.plmn.mcc = in->choice.nG_RAN_CGI.plmn.mcc;
      out->choice.nG_RAN_CGI.plmn.mnc = in->choice.nG_RAN_CGI.plmn.mnc;
      out->choice.nG_RAN_CGI.plmn.mnc_digit_length = in->choice.nG_RAN_CGI.plmn.mnc_digit_length;
      out->choice.nG_RAN_CGI.nr_cellid = in->choice.nG_RAN_CGI.nr_cellid;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NRARFCN:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NRARFCN;
      out->choice.nRARFCN = in->choice.nRARFCN;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PRSCONFIGURATION:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PRSCONFIGURATION;
      PRINT_ERROR("TRP information type response item PRS configuration unsupported\n");
      return false;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SSBINFORMATION:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SSBINFORMATION;
      PRINT_ERROR("TRP information type response item SSB Information unsupported\n");
      return false;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SFNINITIALISATIONTIME:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SFNINITIALISATIONTIME;
      PRINT_ERROR("TRP information type response item SFN Initialization Time unsupported\n");
      return false;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SPATIALDIRECTIONINFORMATION:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SPATIALDIRECTIONINFORMATION;
      PRINT_ERROR("TRP information type response item Spatial Direction Information unsupported\n");
      return false;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_GEOGRAPHICALCOORDINATES:
      out->present = F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_GEOGRAPHICALCOORDINATES;
      _F1_CHECK_EXP(cp_geographical_coordinates(&in->choice.geographicalCoordinates, &out->choice.geographicalCoordinates));
      break;
    default:
      PRINT_ERROR("received illegal trp information type response item %d\n", in->present);
      return false;
      break;
  }
  return true;
}

static bool eq_trp_info_type_response_item(f1ap_trp_information_type_response_item_t *in,
                                           f1ap_trp_information_type_response_item_t *out)
{
  _F1_EQ_CHECK_INT(in->present, out->present);
  switch (in->present) {
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NOTHING:
      // nothing to check
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PCI_NR:
      _F1_EQ_CHECK_INT(in->choice.pCI_NR, out->choice.pCI_NR);
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NG_RAN_CGI:
      _F1_EQ_CHECK_INT(in->choice.nG_RAN_CGI.plmn.mcc, out->choice.nG_RAN_CGI.plmn.mcc);
      _F1_EQ_CHECK_INT(in->choice.nG_RAN_CGI.plmn.mnc, out->choice.nG_RAN_CGI.plmn.mnc);
      _F1_EQ_CHECK_INT(in->choice.nG_RAN_CGI.plmn.mnc_digit_length, out->choice.nG_RAN_CGI.plmn.mnc_digit_length);
      _F1_EQ_CHECK_LONG(in->choice.nG_RAN_CGI.nr_cellid, out->choice.nG_RAN_CGI.nr_cellid);
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NRARFCN:
      _F1_EQ_CHECK_INT(in->choice.nRARFCN, out->choice.nRARFCN);
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PRSCONFIGURATION:
      PRINT_ERROR("TRP information type response item PRS configuration unsupported\n");
      return false;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SSBINFORMATION:
      PRINT_ERROR("TRP information type response item SSB Information unsupported\n");
      return false;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SFNINITIALISATIONTIME:
      PRINT_ERROR("TRP information type response item SFN Initialization Time unsupported\n");
      return false;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SPATIALDIRECTIONINFORMATION:
      PRINT_ERROR("TRP information type response item Spatial Direction Information unsupported\n");
      return false;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_GEOGRAPHICALCOORDINATES:
      _F1_CHECK_EXP(eq_geographical_coordinates(&in->choice.geographicalCoordinates, &out->choice.geographicalCoordinates));
      break;
    default:
      PRINT_ERROR("received illegal trp information type response item %d\n", in->present);
      return false;
      break;
  }
  return true;
}

static void encode_positioning_measurement_result(F1AP_PosMeasurementResult_t *f1_posMeasurementResult,
                                                  f1ap_pos_measurement_result_t *posMeasurementResult)
{
  for (int i = 0; i < posMeasurementResult->f1ap_pos_measurement_result_length; i++) {
    asn1cSequenceAdd(f1_posMeasurementResult->list, F1AP_PosMeasurementResultItem_t, f1_pos_measurement_result_item);
    f1ap_pos_measurement_result_item_t *pos_measurement_result_item = &posMeasurementResult->pos_measurement_result_item[i];

    // measuredResultsValue
    F1AP_MeasuredResultsValue_t *f1_measuredResultsValue = &f1_pos_measurement_result_item->measuredResultsValue;
    f1ap_measured_results_value_t *measuredResultsValue = &pos_measurement_result_item->measuredResultsValue;

    switch (measuredResultsValue->present) {
      case F1AP_MEASURED_RESULTS_VALUE_PR_NOTHING:
        f1_measuredResultsValue->present = F1AP_MeasuredResultsValue_PR_NOTHING;
        break;
      // Angle of Arrival
      case F1AP_MEASURED_RESULTS_VALUE_PR_UL_ANGLEOFARRIVAL:
        f1_measuredResultsValue->present = F1AP_MeasuredResultsValue_PR_uL_AngleOfArrival;
        asn1cCalloc(f1_measuredResultsValue->choice.uL_AngleOfArrival, f1_uL_AngleOfArrival);
        f1ap_ul_aoa_t *uL_AngleOfArrival = &measuredResultsValue->choice.uL_AngleOfArrival;

        f1_uL_AngleOfArrival->azimuthAoA = uL_AngleOfArrival->azimuthAoA;
        if (uL_AngleOfArrival->zenithAoA) {
          asn1cCalloc(f1_uL_AngleOfArrival->zenithAoA, f1_zenithAoA);
          *f1_zenithAoA = *uL_AngleOfArrival->zenithAoA;
        }
        if (uL_AngleOfArrival->lCS_to_GCS_TranslationAoA) {
          asn1cCalloc(f1_uL_AngleOfArrival->lCS_to_GCS_TranslationAoA, f1_lCS_to_GCS_TranslationAoA);
          f1ap_lcs_to_gcs_translationaoa_t *lCS_to_GCS_TranslationAoA = uL_AngleOfArrival->lCS_to_GCS_TranslationAoA;

          f1_lCS_to_GCS_TranslationAoA->alpha = lCS_to_GCS_TranslationAoA->alpha;
          f1_lCS_to_GCS_TranslationAoA->beta = lCS_to_GCS_TranslationAoA->beta;
          f1_lCS_to_GCS_TranslationAoA->gamma = lCS_to_GCS_TranslationAoA->gamma;
        }
        break;
      // UL SRS RSRP
      case F1AP_MEASURED_RESULTS_VALUE_PR_UL_SRS_RSRP:
        f1_measuredResultsValue->present = F1AP_MeasuredResultsValue_PR_uL_SRS_RSRP;
        f1_measuredResultsValue->choice.uL_SRS_RSRP = measuredResultsValue->choice.uL_SRS_RSRP;
        break;
      // UL RTOA
      case F1AP_MEASURED_RESULTS_VALUE_PR_UL_RTOA:
        f1_measuredResultsValue->present = F1AP_MeasuredResultsValue_PR_uL_RTOA;
        asn1cCalloc(f1_measuredResultsValue->choice.uL_RTOA, f1_uL_RTOA);
        f1ap_ul_rtoa_measurement_t *uL_RTOA = &measuredResultsValue->choice.uL_RTOA;

        switch (uL_RTOA->uL_RTOA_MeasurementItem.present) {
          case F1AP_ULRTOAMEAS_PR_NOTHING:
            f1_uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_UL_RTOA_MeasurementItem_PR_NOTHING;
            break;
          case F1AP_ULRTOAMEAS_PR_K0:
            f1_uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_UL_RTOA_MeasurementItem_PR_k0;
            f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k0 = uL_RTOA->uL_RTOA_MeasurementItem.choice.k0;
            break;
          case F1AP_ULRTOAMEAS_PR_K1:
            f1_uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_UL_RTOA_MeasurementItem_PR_k1;
            f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k1 = uL_RTOA->uL_RTOA_MeasurementItem.choice.k1;
            break;
          case F1AP_ULRTOAMEAS_PR_K2:
            f1_uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_UL_RTOA_MeasurementItem_PR_k2;
            f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k2 = uL_RTOA->uL_RTOA_MeasurementItem.choice.k2;
            break;
          case F1AP_ULRTOAMEAS_PR_K3:
            f1_uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_UL_RTOA_MeasurementItem_PR_k3;
            f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k3 = uL_RTOA->uL_RTOA_MeasurementItem.choice.k3;
            break;
          case F1AP_ULRTOAMEAS_PR_K4:
            f1_uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_UL_RTOA_MeasurementItem_PR_k4;
            f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k4 = uL_RTOA->uL_RTOA_MeasurementItem.choice.k4;
            break;
          case F1AP_ULRTOAMEAS_PR_K5:
            f1_uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_UL_RTOA_MeasurementItem_PR_k5;
            f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k5 = uL_RTOA->uL_RTOA_MeasurementItem.choice.k5;
            break;
          default:
            AssertFatal(false, "Illegal uL_RTOA_MeasurementItem %d\n", uL_RTOA->uL_RTOA_MeasurementItem.present);
            break;
        }
        break;
      // gNB RX-TX Time Diff
      case F1AP_MEASURED_RESULTS_VALUE_PR_GNB_RXTXTIMEDIFF:
        f1_measuredResultsValue->present = F1AP_MeasuredResultsValue_PR_gNB_RxTxTimeDiff;
        asn1cCalloc(f1_measuredResultsValue->choice.gNB_RxTxTimeDiff, f1_gNB_RxTxTimeDiff);

        f1ap_gnb_rx_tx_time_diff_t *gNB_RxTxTimeDiff = &measuredResultsValue->choice.gNB_RxTxTimeDiff;

        switch (gNB_RxTxTimeDiff->rxTxTimeDiff.present) {
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_NOTHING:
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRxTxTimeDiffMeas_PR_NOTHING;
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K0:
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRxTxTimeDiffMeas_PR_k0;
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k0 = gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k0;
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K1:
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRxTxTimeDiffMeas_PR_k1;
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k1 = gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k1;
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K2:
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRxTxTimeDiffMeas_PR_k2;
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k2 = gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k2;
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K3:
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRxTxTimeDiffMeas_PR_k3;
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k3 = gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k3;
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K4:
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRxTxTimeDiffMeas_PR_k4;
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k4 = gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k4;
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K5:
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRxTxTimeDiffMeas_PR_k5;
            f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k5 = gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k5;
            break;
          default:
            AssertFatal(false, "Illegal rxTxTimeDiff value %d\n", gNB_RxTxTimeDiff->rxTxTimeDiff.present);
            break;
        }
        break;
      default:
        AssertFatal(false, "Illegal measuredResultsValue %d\n", measuredResultsValue->present);
        break;
    }

    // timeStamp
    F1AP_TimeStamp_t *f1_timeStamp = &f1_pos_measurement_result_item->timeStamp;
    f1ap_time_stamp_t *timeStamp = &pos_measurement_result_item->timeStamp;
    f1_timeStamp->systemFrameNumber = timeStamp->systemFrameNumber;
    switch (timeStamp->slotIndex.present) {
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_NOTHING:
        f1_timeStamp->slotIndex.present = F1AP_TimeStampSlotIndex_PR_NOTHING;
        break;
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_15:
        f1_timeStamp->slotIndex.present = F1AP_TimeStampSlotIndex_PR_sCS_15;
        f1_timeStamp->slotIndex.choice.sCS_15 = timeStamp->slotIndex.choice.sCS_15;
        break;
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_30:
        f1_timeStamp->slotIndex.present = F1AP_TimeStampSlotIndex_PR_sCS_30;
        f1_timeStamp->slotIndex.choice.sCS_30 = timeStamp->slotIndex.choice.sCS_30;
        break;
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_60:
        f1_timeStamp->slotIndex.present = F1AP_TimeStampSlotIndex_PR_sCS_60;
        f1_timeStamp->slotIndex.choice.sCS_60 = timeStamp->slotIndex.choice.sCS_60;
        break;
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_120:
        f1_timeStamp->slotIndex.present = F1AP_TimeStampSlotIndex_PR_sCS_120;
        f1_timeStamp->slotIndex.choice.sCS_120 = timeStamp->slotIndex.choice.sCS_120;
        break;
      default:
        AssertFatal(false, "Illegal slotIndex value %d\n", timeStamp->slotIndex.present);
        break;
    }
  }
}

static bool decode_positioning_measurement_result(F1AP_PosMeasurementResult_t *f1_posMeasurementResult,
                                                  f1ap_pos_measurement_result_t *posMeasurementResult)
{
  uint32_t pos_meas_result_length = f1_posMeasurementResult->list.count;
  posMeasurementResult->f1ap_pos_measurement_result_length = pos_meas_result_length;
  posMeasurementResult->pos_measurement_result_item =
      calloc_or_fail(pos_meas_result_length, sizeof(*posMeasurementResult->pos_measurement_result_item));
  for (int i = 0; i < pos_meas_result_length; i++) {
    F1AP_PosMeasurementResultItem_t *f1_pos_measurement_result_item = f1_posMeasurementResult->list.array[i];
    f1ap_pos_measurement_result_item_t *pos_measurement_result_item = &posMeasurementResult->pos_measurement_result_item[i];

    // measuredResultsValue
    F1AP_MeasuredResultsValue_t *f1_measuredResultsValue = &f1_pos_measurement_result_item->measuredResultsValue;
    f1ap_measured_results_value_t *measuredResultsValue = &pos_measurement_result_item->measuredResultsValue;

    switch (f1_measuredResultsValue->present) {
      case F1AP_MeasuredResultsValue_PR_NOTHING:
        measuredResultsValue->present = F1AP_MEASURED_RESULTS_VALUE_PR_NOTHING;
        break;
      // Angle of Arrival
      case F1AP_MeasuredResultsValue_PR_uL_AngleOfArrival:
        measuredResultsValue->present = F1AP_MEASURED_RESULTS_VALUE_PR_UL_ANGLEOFARRIVAL;

        F1AP_UL_AoA_t *f1_uL_AngleOfArrival = f1_measuredResultsValue->choice.uL_AngleOfArrival;
        f1ap_ul_aoa_t *uL_AngleOfArrival = &measuredResultsValue->choice.uL_AngleOfArrival;

        uL_AngleOfArrival->azimuthAoA = f1_uL_AngleOfArrival->azimuthAoA;
        if (f1_uL_AngleOfArrival->zenithAoA) {
          uL_AngleOfArrival->zenithAoA = calloc_or_fail(1, sizeof(*uL_AngleOfArrival->zenithAoA));
          *uL_AngleOfArrival->zenithAoA = *f1_uL_AngleOfArrival->zenithAoA;
        }
        if (f1_uL_AngleOfArrival->lCS_to_GCS_TranslationAoA) {
          uL_AngleOfArrival->lCS_to_GCS_TranslationAoA = calloc_or_fail(1, sizeof(*uL_AngleOfArrival->lCS_to_GCS_TranslationAoA));
          f1ap_lcs_to_gcs_translationaoa_t *lCS_to_GCS_TranslationAoA = uL_AngleOfArrival->lCS_to_GCS_TranslationAoA;
          F1AP_LCS_to_GCS_TranslationAoA_t *f1_lCS_to_GCS_TranslationAoA = f1_uL_AngleOfArrival->lCS_to_GCS_TranslationAoA;

          lCS_to_GCS_TranslationAoA->alpha = f1_lCS_to_GCS_TranslationAoA->alpha;
          lCS_to_GCS_TranslationAoA->beta = f1_lCS_to_GCS_TranslationAoA->beta;
          lCS_to_GCS_TranslationAoA->gamma = f1_lCS_to_GCS_TranslationAoA->gamma;
        }
        break;
      // UL SRS RSRP
      case F1AP_MeasuredResultsValue_PR_uL_SRS_RSRP:
        measuredResultsValue->present = F1AP_MEASURED_RESULTS_VALUE_PR_UL_SRS_RSRP;
        measuredResultsValue->choice.uL_SRS_RSRP = f1_measuredResultsValue->choice.uL_SRS_RSRP;
        break;
      // UL RTOA
      case F1AP_MeasuredResultsValue_PR_uL_RTOA:
        measuredResultsValue->present = F1AP_MEASURED_RESULTS_VALUE_PR_UL_RTOA;
        F1AP_UL_RTOA_Measurement_t *f1_uL_RTOA = f1_measuredResultsValue->choice.uL_RTOA;
        f1ap_ul_rtoa_measurement_t *uL_RTOA = &measuredResultsValue->choice.uL_RTOA;

        switch (f1_uL_RTOA->uL_RTOA_MeasurementItem.present) {
          case F1AP_UL_RTOA_MeasurementItem_PR_NOTHING:
            uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_ULRTOAMEAS_PR_NOTHING;
            break;
          case F1AP_UL_RTOA_MeasurementItem_PR_k0:
            uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_ULRTOAMEAS_PR_K0;
            uL_RTOA->uL_RTOA_MeasurementItem.choice.k0 = f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k0;
            break;
          case F1AP_UL_RTOA_MeasurementItem_PR_k1:
            uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_ULRTOAMEAS_PR_K1;
            uL_RTOA->uL_RTOA_MeasurementItem.choice.k1 = f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k1;
            break;
          case F1AP_UL_RTOA_MeasurementItem_PR_k2:
            uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_ULRTOAMEAS_PR_K2;
            uL_RTOA->uL_RTOA_MeasurementItem.choice.k2 = f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k2;
            break;
          case F1AP_UL_RTOA_MeasurementItem_PR_k3:
            uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_ULRTOAMEAS_PR_K3;
            uL_RTOA->uL_RTOA_MeasurementItem.choice.k3 = f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k3;
            break;
          case F1AP_UL_RTOA_MeasurementItem_PR_k4:
            uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_ULRTOAMEAS_PR_K4;
            uL_RTOA->uL_RTOA_MeasurementItem.choice.k4 = f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k4;
            break;
          case F1AP_UL_RTOA_MeasurementItem_PR_k5:
            uL_RTOA->uL_RTOA_MeasurementItem.present = F1AP_ULRTOAMEAS_PR_K5;
            uL_RTOA->uL_RTOA_MeasurementItem.choice.k5 = f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k5;
            break;
          default:
            AssertError(false, return false, "Illegal uL_RTOA_MeasurementItem %d\n", f1_uL_RTOA->uL_RTOA_MeasurementItem.present);
            break;
        }
        break;
      // gNB RX-TX Time Diff
      case F1AP_MeasuredResultsValue_PR_gNB_RxTxTimeDiff:
        measuredResultsValue->present = F1AP_MEASURED_RESULTS_VALUE_PR_GNB_RXTXTIMEDIFF;
        F1AP_GNB_RxTxTimeDiff_t *f1_gNB_RxTxTimeDiff = f1_measuredResultsValue->choice.gNB_RxTxTimeDiff;

        f1ap_gnb_rx_tx_time_diff_t *gNB_RxTxTimeDiff = &measuredResultsValue->choice.gNB_RxTxTimeDiff;

        switch (f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present) {
          case F1AP_GNBRxTxTimeDiffMeas_PR_NOTHING:
            gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRXTXTIMEDIFFMEAS_PR_NOTHING;
            break;
          case F1AP_GNBRxTxTimeDiffMeas_PR_k0:
            gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRXTXTIMEDIFFMEAS_PR_K0;
            gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k0 = f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k0;
            break;
          case F1AP_GNBRxTxTimeDiffMeas_PR_k1:
            gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRXTXTIMEDIFFMEAS_PR_K1;
            gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k1 = f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k1;
            break;
          case F1AP_GNBRxTxTimeDiffMeas_PR_k2:
            gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRXTXTIMEDIFFMEAS_PR_K2;
            gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k2 = f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k2;
            break;
          case F1AP_GNBRxTxTimeDiffMeas_PR_k3:
            gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRXTXTIMEDIFFMEAS_PR_K3;
            gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k3 = f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k3;
            break;
          case F1AP_GNBRxTxTimeDiffMeas_PR_k4:
            gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRXTXTIMEDIFFMEAS_PR_K4;
            gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k4 = f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k4;
            break;
          case F1AP_GNBRxTxTimeDiffMeas_PR_k5:
            gNB_RxTxTimeDiff->rxTxTimeDiff.present = F1AP_GNBRXTXTIMEDIFFMEAS_PR_K5;
            gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k5 = f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k5;
            break;
          default:
            AssertError(false, return false, "Illegal rxTxTimeDiff value %d\n", f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present);
            break;
        }
        break;
      default:
        AssertError(false, return false, "Illegal measuredResultsValue %d\n", f1_measuredResultsValue->present);
        break;
    }

    // timeStamp
    F1AP_TimeStamp_t *f1_timeStamp = &f1_pos_measurement_result_item->timeStamp;
    f1ap_time_stamp_t *timeStamp = &pos_measurement_result_item->timeStamp;
    timeStamp->systemFrameNumber = f1_timeStamp->systemFrameNumber;
    switch (f1_timeStamp->slotIndex.present) {
      case F1AP_TimeStampSlotIndex_PR_NOTHING:
        timeStamp->slotIndex.present = F1AP_TIME_STAMP_SLOT_INDEX_PR_NOTHING;
        break;
      case F1AP_TimeStampSlotIndex_PR_sCS_15:
        timeStamp->slotIndex.present = F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_15;
        timeStamp->slotIndex.choice.sCS_15 = f1_timeStamp->slotIndex.choice.sCS_15;
        break;
      case F1AP_TimeStampSlotIndex_PR_sCS_30:
        timeStamp->slotIndex.present = F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_30;
        timeStamp->slotIndex.choice.sCS_30 = f1_timeStamp->slotIndex.choice.sCS_30;
        break;
      case F1AP_TimeStampSlotIndex_PR_sCS_60:
        timeStamp->slotIndex.present = F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_60;
        timeStamp->slotIndex.choice.sCS_60 = f1_timeStamp->slotIndex.choice.sCS_60;
        break;
      case F1AP_TimeStampSlotIndex_PR_sCS_120:
        timeStamp->slotIndex.present = F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_120;
        timeStamp->slotIndex.choice.sCS_120 = f1_timeStamp->slotIndex.choice.sCS_120;
        break;
      default:
        AssertError(false, return false, "Illegal slotIndex value %d\n", f1_timeStamp->slotIndex.present);
        break;
    }
  }
  return true;
}

static void cp_positioning_measurement_result(f1ap_pos_measurement_result_t *f1_posMeasurementResult,
                                              f1ap_pos_measurement_result_t *posMeasurementResult)
{
  uint32_t pos_meas_result_length = f1_posMeasurementResult->f1ap_pos_measurement_result_length;
  posMeasurementResult->f1ap_pos_measurement_result_length = pos_meas_result_length;
  posMeasurementResult->pos_measurement_result_item =
      calloc_or_fail(pos_meas_result_length, sizeof(*posMeasurementResult->pos_measurement_result_item));
  for (int i = 0; i < pos_meas_result_length; i++) {
    f1ap_pos_measurement_result_item_t *f1_pos_measurement_result_item = &f1_posMeasurementResult->pos_measurement_result_item[i];
    f1ap_pos_measurement_result_item_t *pos_measurement_result_item = &posMeasurementResult->pos_measurement_result_item[i];

    // measuredResultsValue
    f1ap_measured_results_value_t *f1_measuredResultsValue = &f1_pos_measurement_result_item->measuredResultsValue;
    f1ap_measured_results_value_t *measuredResultsValue = &pos_measurement_result_item->measuredResultsValue;

    measuredResultsValue->present = f1_measuredResultsValue->present;
    switch (f1_measuredResultsValue->present) {
      case F1AP_MEASURED_RESULTS_VALUE_PR_NOTHING:
        // nothing to copy
        break;
      // Angle of Arrival
      case F1AP_MEASURED_RESULTS_VALUE_PR_UL_ANGLEOFARRIVAL: {
        f1ap_ul_aoa_t *f1_uL_AngleOfArrival = &f1_measuredResultsValue->choice.uL_AngleOfArrival;
        f1ap_ul_aoa_t *uL_AngleOfArrival = &measuredResultsValue->choice.uL_AngleOfArrival;

        uL_AngleOfArrival->azimuthAoA = f1_uL_AngleOfArrival->azimuthAoA;
        if (f1_uL_AngleOfArrival->zenithAoA) {
          uL_AngleOfArrival->zenithAoA = calloc_or_fail(1, sizeof(*uL_AngleOfArrival->zenithAoA));
          *uL_AngleOfArrival->zenithAoA = *f1_uL_AngleOfArrival->zenithAoA;
        }
        if (f1_uL_AngleOfArrival->lCS_to_GCS_TranslationAoA) {
          uL_AngleOfArrival->lCS_to_GCS_TranslationAoA = calloc_or_fail(1, sizeof(*uL_AngleOfArrival->lCS_to_GCS_TranslationAoA));

          f1ap_lcs_to_gcs_translationaoa_t *lCS_to_GCS_TranslationAoA = uL_AngleOfArrival->lCS_to_GCS_TranslationAoA;
          f1ap_lcs_to_gcs_translationaoa_t *f1_lCS_to_GCS_TranslationAoA = f1_uL_AngleOfArrival->lCS_to_GCS_TranslationAoA;

          lCS_to_GCS_TranslationAoA->alpha = f1_lCS_to_GCS_TranslationAoA->alpha;
          lCS_to_GCS_TranslationAoA->beta = f1_lCS_to_GCS_TranslationAoA->beta;
          lCS_to_GCS_TranslationAoA->gamma = f1_lCS_to_GCS_TranslationAoA->gamma;
        }
        break;
      }
      // UL SRS RSRP
      case F1AP_MEASURED_RESULTS_VALUE_PR_UL_SRS_RSRP:
        measuredResultsValue->choice.uL_SRS_RSRP = f1_measuredResultsValue->choice.uL_SRS_RSRP;
        break;
      // UL RTOA
      case F1AP_MEASURED_RESULTS_VALUE_PR_UL_RTOA: {
        f1ap_ul_rtoa_measurement_t *f1_uL_RTOA = &f1_measuredResultsValue->choice.uL_RTOA;
        f1ap_ul_rtoa_measurement_t *uL_RTOA = &measuredResultsValue->choice.uL_RTOA;

        switch (f1_uL_RTOA->uL_RTOA_MeasurementItem.present) {
          case F1AP_ULRTOAMEAS_PR_NOTHING:
            break;
          case F1AP_ULRTOAMEAS_PR_K0:
            uL_RTOA->uL_RTOA_MeasurementItem.choice.k0 = f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k0;
            break;
          case F1AP_ULRTOAMEAS_PR_K1:
            uL_RTOA->uL_RTOA_MeasurementItem.choice.k1 = f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k1;
            break;
          case F1AP_ULRTOAMEAS_PR_K2:
            uL_RTOA->uL_RTOA_MeasurementItem.choice.k2 = f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k2;
            break;
          case F1AP_ULRTOAMEAS_PR_K3:
            uL_RTOA->uL_RTOA_MeasurementItem.choice.k3 = f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k3;
            break;
          case F1AP_ULRTOAMEAS_PR_K4:
            uL_RTOA->uL_RTOA_MeasurementItem.choice.k4 = f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k4;
            break;
          case F1AP_ULRTOAMEAS_PR_K5:
            uL_RTOA->uL_RTOA_MeasurementItem.choice.k5 = f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k5;
            break;
          default:
            AssertFatal(false, "Illegal uL_RTOA_MeasurementItem %d\n", f1_uL_RTOA->uL_RTOA_MeasurementItem.present);
            break;
        }
        break;
      }
      // gNB RX-TX Time Diff
      case F1AP_MEASURED_RESULTS_VALUE_PR_GNB_RXTXTIMEDIFF: {
        f1ap_gnb_rx_tx_time_diff_t *f1_gNB_RxTxTimeDiff = &f1_measuredResultsValue->choice.gNB_RxTxTimeDiff;

        f1ap_gnb_rx_tx_time_diff_t *gNB_RxTxTimeDiff = &measuredResultsValue->choice.gNB_RxTxTimeDiff;

        f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present = gNB_RxTxTimeDiff->rxTxTimeDiff.present;
        switch (f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present) {
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_NOTHING:
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K0:
            gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k0 = f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k0;
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K1:
            gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k1 = f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k1;
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K2:
            gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k2 = f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k2;
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K3:
            gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k3 = f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k3;
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K4:
            gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k4 = f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k4;
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K5:
            gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k5 = f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k5;
            break;
          default:
            AssertFatal(false, "Illegal rxTxTimeDiff value %d\n", f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present);
            break;
        }
        break;
      }
      default:
        AssertFatal(false, "Illegal measuredResultsValue %d\n", f1_measuredResultsValue->present);
        break;
    }

    // timeStamp
    f1ap_time_stamp_t *f1_timeStamp = &f1_pos_measurement_result_item->timeStamp;
    f1ap_time_stamp_t *timeStamp = &pos_measurement_result_item->timeStamp;
    timeStamp->systemFrameNumber = f1_timeStamp->systemFrameNumber;
    switch (f1_timeStamp->slotIndex.present) {
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_NOTHING:
        break;
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_15:
        timeStamp->slotIndex.choice.sCS_15 = f1_timeStamp->slotIndex.choice.sCS_15;
        break;
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_30:
        timeStamp->slotIndex.choice.sCS_30 = f1_timeStamp->slotIndex.choice.sCS_30;
        break;
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_60:
        timeStamp->slotIndex.choice.sCS_60 = f1_timeStamp->slotIndex.choice.sCS_60;
        break;
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_120:
        timeStamp->slotIndex.choice.sCS_120 = f1_timeStamp->slotIndex.choice.sCS_120;
        break;
      default:
        AssertFatal(false, "Illegal slotIndex value %d\n", f1_timeStamp->slotIndex.present);
        break;
    }
  }
}

static bool eq_positioning_measurement_result(f1ap_pos_measurement_result_t *f1_posMeasurementResult,
                                              f1ap_pos_measurement_result_t *posMeasurementResult)
{
  uint32_t pos_meas_result_length = f1_posMeasurementResult->f1ap_pos_measurement_result_length;
  _F1_EQ_CHECK_INT(posMeasurementResult->f1ap_pos_measurement_result_length, pos_meas_result_length);
  for (int i = 0; i < pos_meas_result_length; i++) {
    f1ap_pos_measurement_result_item_t *f1_pos_measurement_result_item = &f1_posMeasurementResult->pos_measurement_result_item[i];
    f1ap_pos_measurement_result_item_t *pos_measurement_result_item = &posMeasurementResult->pos_measurement_result_item[i];

    // measuredResultsValue
    f1ap_measured_results_value_t *f1_measuredResultsValue = &f1_pos_measurement_result_item->measuredResultsValue;
    f1ap_measured_results_value_t *measuredResultsValue = &pos_measurement_result_item->measuredResultsValue;

    _F1_EQ_CHECK_INT(measuredResultsValue->present, f1_measuredResultsValue->present);
    switch (measuredResultsValue->present) {
      case F1AP_MEASURED_RESULTS_VALUE_PR_NOTHING:
        // nothing to check
        break;
      // Angle of Arrival
      case F1AP_MEASURED_RESULTS_VALUE_PR_UL_ANGLEOFARRIVAL: {
        f1ap_ul_aoa_t *f1_uL_AngleOfArrival = &f1_measuredResultsValue->choice.uL_AngleOfArrival;
        f1ap_ul_aoa_t *uL_AngleOfArrival = &measuredResultsValue->choice.uL_AngleOfArrival;

        _F1_EQ_CHECK_INT(uL_AngleOfArrival->azimuthAoA, f1_uL_AngleOfArrival->azimuthAoA);
        if (f1_uL_AngleOfArrival->zenithAoA) {
          _F1_EQ_CHECK_INT(*uL_AngleOfArrival->zenithAoA, *f1_uL_AngleOfArrival->zenithAoA);
        }
        if (f1_uL_AngleOfArrival->lCS_to_GCS_TranslationAoA) {
          f1ap_lcs_to_gcs_translationaoa_t *lCS_to_GCS_TranslationAoA = uL_AngleOfArrival->lCS_to_GCS_TranslationAoA;
          f1ap_lcs_to_gcs_translationaoa_t *f1_lCS_to_GCS_TranslationAoA = f1_uL_AngleOfArrival->lCS_to_GCS_TranslationAoA;

          _F1_EQ_CHECK_INT(lCS_to_GCS_TranslationAoA->alpha, f1_lCS_to_GCS_TranslationAoA->alpha);
          _F1_EQ_CHECK_INT(lCS_to_GCS_TranslationAoA->beta, f1_lCS_to_GCS_TranslationAoA->beta);
          _F1_EQ_CHECK_INT(lCS_to_GCS_TranslationAoA->gamma, f1_lCS_to_GCS_TranslationAoA->gamma);
        }
        break;
      }
      // UL SRS RSRP
      case F1AP_MEASURED_RESULTS_VALUE_PR_UL_SRS_RSRP:
        _F1_EQ_CHECK_INT(measuredResultsValue->choice.uL_SRS_RSRP, f1_measuredResultsValue->choice.uL_SRS_RSRP);
        break;
      // UL RTOA
      case F1AP_MEASURED_RESULTS_VALUE_PR_UL_RTOA: {
        f1ap_ul_rtoa_measurement_t *f1_uL_RTOA = &f1_measuredResultsValue->choice.uL_RTOA;
        f1ap_ul_rtoa_measurement_t *uL_RTOA = &measuredResultsValue->choice.uL_RTOA;

        switch (f1_uL_RTOA->uL_RTOA_MeasurementItem.present) {
          case F1AP_ULRTOAMEAS_PR_NOTHING:
            break;
          case F1AP_ULRTOAMEAS_PR_K0:
            _F1_EQ_CHECK_INT(uL_RTOA->uL_RTOA_MeasurementItem.choice.k0, f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k0);
            break;
          case F1AP_ULRTOAMEAS_PR_K1:
            _F1_EQ_CHECK_INT(uL_RTOA->uL_RTOA_MeasurementItem.choice.k1, f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k1);
            break;
          case F1AP_ULRTOAMEAS_PR_K2:
            _F1_EQ_CHECK_INT(uL_RTOA->uL_RTOA_MeasurementItem.choice.k2, f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k2);
            break;
          case F1AP_ULRTOAMEAS_PR_K3:
            _F1_EQ_CHECK_INT(uL_RTOA->uL_RTOA_MeasurementItem.choice.k3, f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k3);
            break;
          case F1AP_ULRTOAMEAS_PR_K4:
            _F1_EQ_CHECK_INT(uL_RTOA->uL_RTOA_MeasurementItem.choice.k4, f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k4);
            break;
          case F1AP_ULRTOAMEAS_PR_K5:
            _F1_EQ_CHECK_INT(uL_RTOA->uL_RTOA_MeasurementItem.choice.k5, f1_uL_RTOA->uL_RTOA_MeasurementItem.choice.k5);
            break;
          default:
            AssertError(false, return false, "Illegal uL_RTOA_MeasurementItem %d\n", f1_uL_RTOA->uL_RTOA_MeasurementItem.present);
            break;
        }
        break;
      }
      // gNB RX-TX Time Diff
      case F1AP_MEASURED_RESULTS_VALUE_PR_GNB_RXTXTIMEDIFF: {
        f1ap_gnb_rx_tx_time_diff_t *f1_gNB_RxTxTimeDiff = &f1_measuredResultsValue->choice.gNB_RxTxTimeDiff;
        f1ap_gnb_rx_tx_time_diff_t *gNB_RxTxTimeDiff = &measuredResultsValue->choice.gNB_RxTxTimeDiff;

        _F1_EQ_CHECK_INT(f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present, gNB_RxTxTimeDiff->rxTxTimeDiff.present);
        switch (f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present) {
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_NOTHING:
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K0:
            _F1_EQ_CHECK_INT(gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k0, f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k0);
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K1:
            _F1_EQ_CHECK_INT(gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k1, f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k1);
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K2:
            _F1_EQ_CHECK_INT(gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k2, f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k2);
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K3:
            _F1_EQ_CHECK_INT(gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k3, f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k3);
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K4:
            _F1_EQ_CHECK_INT(gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k4, f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k4);
            break;
          case F1AP_GNBRXTXTIMEDIFFMEAS_PR_K5:
            _F1_EQ_CHECK_INT(gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k5, f1_gNB_RxTxTimeDiff->rxTxTimeDiff.choice.k5);
            break;
          default:
            AssertError(false, return false, "Illegal rxTxTimeDiff value %d\n", f1_gNB_RxTxTimeDiff->rxTxTimeDiff.present);
            break;
        }
        break;
      }
      default:
        AssertError(false, return false, "Illegal measuredResultsValue %d\n", f1_measuredResultsValue->present);
        break;
    }

    // timeStamp
    f1ap_time_stamp_t *f1_timeStamp = &f1_pos_measurement_result_item->timeStamp;
    f1ap_time_stamp_t *timeStamp = &pos_measurement_result_item->timeStamp;
    _F1_EQ_CHECK_INT(timeStamp->systemFrameNumber, f1_timeStamp->systemFrameNumber);
    switch (f1_timeStamp->slotIndex.present) {
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_NOTHING:
        break;
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_15:
        _F1_EQ_CHECK_INT(timeStamp->slotIndex.choice.sCS_15, f1_timeStamp->slotIndex.choice.sCS_15);
        break;
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_30:
        _F1_EQ_CHECK_INT(timeStamp->slotIndex.choice.sCS_30, f1_timeStamp->slotIndex.choice.sCS_30);
        break;
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_60:
        _F1_EQ_CHECK_INT(timeStamp->slotIndex.choice.sCS_60, f1_timeStamp->slotIndex.choice.sCS_60);
        break;
      case F1AP_TIME_STAMP_SLOT_INDEX_PR_SCS_120:
        _F1_EQ_CHECK_INT(timeStamp->slotIndex.choice.sCS_120, f1_timeStamp->slotIndex.choice.sCS_120);
        break;
      default:
        AssertError(false, return false, "Illegal slotIndex value %d\n", f1_timeStamp->slotIndex.present);
        break;
    }
  }
  return true;
}

/**
 * @brief Encode F1 positioning information request to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_information_req(const f1ap_positioning_information_req_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_initiatingMessage;
  asn1cCalloc(pdu->choice.initiatingMessage, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningInformationExchange;
  tmp->criticality = F1AP_Criticality_reject;
  tmp->value.present = F1AP_InitiatingMessage__value_PR_PositioningInformationRequest;
  F1AP_PositioningInformationRequest_t *out = &tmp->value.choice.PositioningInformationRequest;

  /* mandatory : GNB_CU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningInformationRequestIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningInformationRequestIEs__value_PR_GNB_CU_UE_F1AP_ID;
  ie1->value.choice.GNB_CU_UE_F1AP_ID = msg->gNB_CU_ue_id;

  /* mandatory : GNB_DU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningInformationRequestIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningInformationRequestIEs__value_PR_GNB_DU_UE_F1AP_ID;
  ie2->value.choice.GNB_DU_UE_F1AP_ID = msg->gNB_DU_ue_id;

  return pdu;
}

/**
 * @brief Decode F1 positioning information request
 */
bool decode_positioning_information_req(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_information_req_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningInformationRequest_t *in = &pdu->choice.initiatingMessage->value.choice.PositioningInformationRequest;
  F1AP_PositioningInformationRequestIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningInformationRequestIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningInformationRequestIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID,
                   true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningInformationRequestIEs__value_PR_GNB_CU_UE_F1AP_ID);
        out->gNB_CU_ue_id = ie->value.choice.GNB_CU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningInformationRequestIEs__value_PR_GNB_DU_UE_F1AP_ID);
        out->gNB_DU_ue_id = ie->value.choice.GNB_DU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_RequestedSRSTransmissionCharacteristics:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 positioning information request deep copy
 */
f1ap_positioning_information_req_t cp_positioning_information_req(const f1ap_positioning_information_req_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_positioning_information_req_t cp = {
      .gNB_CU_ue_id = orig->gNB_CU_ue_id,
      .gNB_DU_ue_id = orig->gNB_DU_ue_id,
  };

  return cp;
}

/**
 * @brief F1 positioning information request equality check
 */
bool eq_positioning_information_req(const f1ap_positioning_information_req_t *a, const f1ap_positioning_information_req_t *b)
{
  _F1_EQ_CHECK_INT(a->gNB_CU_ue_id, b->gNB_CU_ue_id);
  _F1_EQ_CHECK_INT(a->gNB_DU_ue_id, b->gNB_DU_ue_id);

  return true;
}

/**
 * @brief Free Allocated F1 positioning information request
 */
void free_positioning_information_req(f1ap_positioning_information_req_t *msg)
{
  // nothing to free
}

/**
 * @brief Encode F1 positioning information response to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_information_resp(const f1ap_positioning_information_resp_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_successfulOutcome;
  asn1cCalloc(pdu->choice.successfulOutcome, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningInformationExchange;
  tmp->criticality = F1AP_Criticality_reject;
  tmp->value.present = F1AP_SuccessfulOutcome__value_PR_PositioningInformationResponse;
  F1AP_PositioningInformationResponse_t *out = &tmp->value.choice.PositioningInformationResponse;

  /* mandatory : GNB_CU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningInformationResponseIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningInformationResponseIEs__value_PR_GNB_CU_UE_F1AP_ID;
  ie1->value.choice.GNB_CU_UE_F1AP_ID = msg->gNB_CU_ue_id;

  /* mandatory : GNB_DU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningInformationResponseIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningInformationResponseIEs__value_PR_GNB_DU_UE_F1AP_ID;
  ie2->value.choice.GNB_DU_UE_F1AP_ID = msg->gNB_DU_ue_id;

  /* optional : SRSConfiguration */
  if (msg->srs_configuration) {
    asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningInformationResponseIEs_t, ie3);
    ie3->id = F1AP_ProtocolIE_ID_id_SRSConfiguration;
    ie3->criticality = F1AP_Criticality_ignore;
    ie3->value.present = F1AP_PositioningInformationResponseIEs__value_PR_SRSConfiguration;

    uint32_t srs_carrier_list_len = msg->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    for (int i = 0; i < srs_carrier_list_len; i++) {
      asn1cSequenceAdd(ie3->value.choice.SRSConfiguration.sRSCarrier_List.list,
                       F1AP_SRSCarrier_List_Item_t,
                       f1_srs_carrier_list_item);
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item = &msg->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      encode_srs_carrier_list(f1_srs_carrier_list_item, srs_carrier_list_item);
    }
  }

  return pdu;
}

/**
 * @brief Decode F1 positioning information response
 */
bool decode_positioning_information_resp(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_information_resp_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningInformationResponse_t *in = &pdu->choice.successfulOutcome->value.choice.PositioningInformationResponse;
  F1AP_PositioningInformationResponseIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningInformationResponseIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningInformationResponseIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningInformationResponseIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_SRSConfiguration,
                   false);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningInformationResponseIEs__value_PR_GNB_CU_UE_F1AP_ID);
        out->gNB_CU_ue_id = ie->value.choice.GNB_CU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningInformationResponseIEs__value_PR_GNB_DU_UE_F1AP_ID);
        out->gNB_DU_ue_id = ie->value.choice.GNB_DU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_SRSConfiguration:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningInformationResponseIEs__value_PR_SRSConfiguration);
        out->srs_configuration = calloc_or_fail(1, sizeof(*out->srs_configuration));
        uint32_t srs_carrier_list_len = ie->value.choice.SRSConfiguration.sRSCarrier_List.list.count;
        AssertError(srs_carrier_list_len > 0, return false, "at least 1 SRS carrier list must be present");
        out->srs_configuration->srs_carrier_list.srs_carrier_list_length = srs_carrier_list_len;
        out->srs_configuration->srs_carrier_list.srs_carrier_list_item =
            calloc_or_fail(srs_carrier_list_len, sizeof(*out->srs_configuration->srs_carrier_list.srs_carrier_list_item));
        for (int i = 0; i < srs_carrier_list_len; i++) {
          F1AP_SRSCarrier_List_Item_t *f1_srs_carrier_list_item = ie->value.choice.SRSConfiguration.sRSCarrier_List.list.array[i];
          f1ap_srs_carrier_list_item_t *srs_carrier_list_item = &out->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
          decode_srs_carrier_list(f1_srs_carrier_list_item, srs_carrier_list_item);
        }
        break;
      case F1AP_ProtocolIE_ID_id_SFNInitialisationTime:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      case F1AP_ProtocolIE_ID_id_CriticalityDiagnostics:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 positioning information response deep copy
 */
f1ap_positioning_information_resp_t cp_positioning_information_resp(const f1ap_positioning_information_resp_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_positioning_information_resp_t cp = {
      .gNB_CU_ue_id = orig->gNB_CU_ue_id,
      .gNB_DU_ue_id = orig->gNB_DU_ue_id,
  };

  /* optional: SRS Configuration */
  if (orig->srs_configuration) {
    cp.srs_configuration = calloc_or_fail(1, sizeof(*cp.srs_configuration));
    uint32_t srs_carrier_list_len = orig->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    cp.srs_configuration->srs_carrier_list.srs_carrier_list_length = srs_carrier_list_len;
    cp.srs_configuration->srs_carrier_list.srs_carrier_list_item =
        calloc_or_fail(srs_carrier_list_len, sizeof(*cp.srs_configuration->srs_carrier_list.srs_carrier_list_item));
    for (int i = 0; i < srs_carrier_list_len; i++) {
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_orig =
          &orig->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_cp = &cp.srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      cp_srs_carrier_list(srs_carrier_list_item_cp, srs_carrier_list_item_orig);
    }
  }

  return cp;
}

/**
 * @brief F1 positioning information response equality check
 */
bool eq_positioning_information_resp(const f1ap_positioning_information_resp_t *a, const f1ap_positioning_information_resp_t *b)
{
  _F1_EQ_CHECK_INT(a->gNB_CU_ue_id, b->gNB_CU_ue_id);
  _F1_EQ_CHECK_INT(a->gNB_DU_ue_id, b->gNB_DU_ue_id);

  /* optional: SRS Configuration (O) */
  if ((a->srs_configuration == NULL) != (b->srs_configuration == NULL)) {
    return false;
  }
  if (a->srs_configuration) {
    uint32_t srs_carrier_list_len = a->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    _F1_EQ_CHECK_INT(b->srs_configuration->srs_carrier_list.srs_carrier_list_length, srs_carrier_list_len);
    for (int i = 0; i < srs_carrier_list_len; i++) {
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_a = &a->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_b = &b->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      _F1_CHECK_EXP(eq_srs_carrier_list(srs_carrier_list_item_a, srs_carrier_list_item_b));
    }
  }

  return true;
}

/**
 * @brief Free Allocated F1 positioning information response
 */
void free_positioning_information_resp(f1ap_positioning_information_resp_t *msg)
{
  /* SRS Configuration (O) */
  if (msg->srs_configuration) {
    uint32_t srs_carrier_list_len = msg->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    for (int i = 0; i < srs_carrier_list_len; i++) {
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item = &msg->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      free(srs_carrier_list_item->uplink_channel_bw_per_scs_list.scs_specific_carrier);

      f1ap_active_ul_bwp_t *active_ul_bwp = &srs_carrier_list_item->active_ul_bwp;
      f1ap_srs_config_t *sRSConfig = &active_ul_bwp->sRSConfig;
      if (sRSConfig->sRSResource_List) {
        f1ap_srs_resource_list_t *srs_resource_list = sRSConfig->sRSResource_List;
        free(srs_resource_list->srs_resource);
        free(sRSConfig->sRSResource_List);
      }
      if (sRSConfig->posSRSResource_List) {
        f1ap_pos_srs_resource_list_t *pos_srs_resource_list = sRSConfig->posSRSResource_List;
        free(pos_srs_resource_list->pos_srs_resource_item);
        free(sRSConfig->posSRSResource_List);
      }
      if (sRSConfig->sRSResourceSet_List) {
        f1ap_srs_resource_set_list_t *srs_resource_set_list = sRSConfig->sRSResourceSet_List;
        uint32_t srs_resource_set_list_length = srs_resource_set_list->srs_resource_set_list_length;
        for (int j = 0; j < srs_resource_set_list_length; j++) {
          f1ap_srs_resource_set_t *srs_resource_set = &srs_resource_set_list->srs_resource_set[j];
          free(srs_resource_set->sRSResourceID_List.srs_resource_id);
        }
        free(srs_resource_set_list->srs_resource_set);
        free(sRSConfig->sRSResourceSet_List);
      }
      if (sRSConfig->posSRSResourceSet_List) {
        f1ap_pos_srs_resource_set_list_t *pos_srs_resource_set_list = sRSConfig->posSRSResourceSet_List;
        uint32_t pos_srs_resource_set_list_length = pos_srs_resource_set_list->pos_srs_resource_set_list_length;
        for (int j = 0; j < pos_srs_resource_set_list_length; j++) {
          f1ap_pos_srs_resource_set_item_t *pos_srs_resource_set = &pos_srs_resource_set_list->pos_srs_resource_set_item[j];
          free(pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id);
        }
        free(pos_srs_resource_set_list->pos_srs_resource_set_item);
        free(sRSConfig->posSRSResourceSet_List);
      }
    }
    free(msg->srs_configuration->srs_carrier_list.srs_carrier_list_item);
    free(msg->srs_configuration);
  }
}

/**
 * @brief Encode F1 positioning information failure to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_information_failure(const f1ap_positioning_information_failure_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_unsuccessfulOutcome;
  asn1cCalloc(pdu->choice.unsuccessfulOutcome, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningInformationExchange;
  tmp->criticality = F1AP_Criticality_reject;
  tmp->value.present = F1AP_UnsuccessfulOutcome__value_PR_PositioningInformationFailure;
  F1AP_PositioningInformationFailure_t *out = &tmp->value.choice.PositioningInformationFailure;

  /* mandatory : GNB_CU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningInformationFailureIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningInformationFailureIEs__value_PR_GNB_CU_UE_F1AP_ID;
  ie1->value.choice.GNB_CU_UE_F1AP_ID = msg->gNB_CU_ue_id;

  /* mandatory : GNB_DU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningInformationFailureIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningInformationFailureIEs__value_PR_GNB_DU_UE_F1AP_ID;
  ie2->value.choice.GNB_DU_UE_F1AP_ID = msg->gNB_DU_ue_id;

  /* mandatory : Cause */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningInformationFailureIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_Cause;
  ie3->criticality = F1AP_Criticality_ignore;
  ie3->value.present = F1AP_PositioningInformationFailureIEs__value_PR_Cause;
  ie3->value.choice.Cause = encode_f1ap_cause(msg->cause, msg->cause_value);

  return pdu;
}

/**
 * @brief Decode F1 positioning information failure
 */
bool decode_positioning_information_failure(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_information_failure_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningInformationFailure_t *in = &pdu->choice.unsuccessfulOutcome->value.choice.PositioningInformationFailure;
  F1AP_PositioningInformationFailureIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningInformationFailureIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningInformationFailureIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningInformationFailureIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_Cause, true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningInformationFailureIEs__value_PR_GNB_CU_UE_F1AP_ID);
        out->gNB_CU_ue_id = ie->value.choice.GNB_CU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningInformationFailureIEs__value_PR_GNB_DU_UE_F1AP_ID);
        out->gNB_DU_ue_id = ie->value.choice.GNB_DU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_Cause:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningInformationFailureIEs__value_PR_Cause);
        _F1_CHECK_EXP(decode_f1ap_cause(ie->value.choice.Cause, &out->cause, &out->cause_value));
        break;
      case F1AP_ProtocolIE_ID_id_CriticalityDiagnostics:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 positioning information failure deep copy
 */
f1ap_positioning_information_failure_t cp_positioning_information_failure(const f1ap_positioning_information_failure_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_positioning_information_failure_t cp = {
      .gNB_CU_ue_id = orig->gNB_CU_ue_id,
      .gNB_DU_ue_id = orig->gNB_DU_ue_id,
      .cause = orig->cause,
      .cause_value = orig->cause_value,
  };

  return cp;
}

/**
 * @brief F1 positioning information failure equality check
 */
bool eq_positioning_information_failure(const f1ap_positioning_information_failure_t *a,
                                        const f1ap_positioning_information_failure_t *b)
{
  _F1_EQ_CHECK_INT(a->gNB_CU_ue_id, b->gNB_CU_ue_id);
  _F1_EQ_CHECK_INT(a->gNB_DU_ue_id, b->gNB_DU_ue_id);
  _F1_EQ_CHECK_INT(a->cause, b->cause);
  _F1_EQ_CHECK_LONG(a->cause_value, b->cause_value);

  return true;
}

/**
 * @brief Free Allocated F1 positioning information failure
 */
void free_positioning_information_failure(f1ap_positioning_information_failure_t *msg)
{
  // nothing to free
}

/**
 * @brief Encode F1 positioning activation request to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_activation_req(const f1ap_positioning_activation_req_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_initiatingMessage;
  asn1cCalloc(pdu->choice.initiatingMessage, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningActivation;
  tmp->criticality = F1AP_Criticality_reject;
  tmp->value.present = F1AP_InitiatingMessage__value_PR_PositioningActivationRequest;
  F1AP_PositioningActivationRequest_t *out = &tmp->value.choice.PositioningActivationRequest;

  /* mandatory : GNB_CU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningActivationRequestIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningActivationRequestIEs__value_PR_GNB_CU_UE_F1AP_ID;
  ie1->value.choice.GNB_CU_UE_F1AP_ID = msg->gNB_CU_ue_id;

  /* mandatory : GNB_DU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningActivationRequestIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningActivationRequestIEs__value_PR_GNB_DU_UE_F1AP_ID;
  ie2->value.choice.GNB_DU_UE_F1AP_ID = msg->gNB_DU_ue_id;

  /* mandatory : SRS type */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningActivationRequestIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_SRSType;
  ie3->criticality = F1AP_Criticality_reject;
  ie3->value.present = F1AP_PositioningActivationRequestIEs__value_PR_SRSType;
  encode_f1ap_srstype(&ie3->value.choice.SRSType, &msg->srs_type);

  return pdu;
}

/**
 * @brief Decode F1 positioning activation request
 */
bool decode_positioning_activation_req(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_activation_req_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningActivationRequest_t *in = &pdu->choice.initiatingMessage->value.choice.PositioningActivationRequest;
  F1AP_PositioningActivationRequestIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningActivationRequestIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningActivationRequestIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningActivationRequestIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_SRSType, true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningActivationRequestIEs__value_PR_GNB_CU_UE_F1AP_ID);
        out->gNB_CU_ue_id = ie->value.choice.GNB_CU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningActivationRequestIEs__value_PR_GNB_DU_UE_F1AP_ID);
        out->gNB_DU_ue_id = ie->value.choice.GNB_DU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_SRSType:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningActivationRequestIEs__value_PR_SRSType);
        _F1_CHECK_EXP(decode_f1ap_srstype(&ie->value.choice.SRSType, &out->srs_type));
        break;
      case F1AP_ProtocolIE_ID_id_ActivationTime:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 positioning activation request deep copy
 */
f1ap_positioning_activation_req_t cp_positioning_activation_req(const f1ap_positioning_activation_req_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_positioning_activation_req_t cp = {
      .gNB_CU_ue_id = orig->gNB_CU_ue_id,
      .gNB_DU_ue_id = orig->gNB_DU_ue_id,
      .srs_type.present = orig->srs_type.present,
  };

  switch (orig->srs_type.present) {
    case F1AP_SRS_TYPE_PR_NOTHING:
      // nothing to copy
      break;
    case F1AP_SRS_TYPE_PR_SEMIPERSISTENTSRS:
      cp.srs_type.choice.semipersistentSRS = calloc_or_fail(1, sizeof(*cp.srs_type.choice.semipersistentSRS));
      cp.srs_type.choice.semipersistentSRS->sRSResourceSetID = orig->srs_type.choice.semipersistentSRS->sRSResourceSetID;
      break;
    case F1AP_SRS_TYPE_PR_APERIODICSRS:
      cp.srs_type.choice.aperiodicSRS = calloc_or_fail(1, sizeof(*cp.srs_type.choice.aperiodicSRS));
      cp.srs_type.choice.aperiodicSRS->aperiodic = orig->srs_type.choice.aperiodicSRS->aperiodic;
      break;
    default:
      PRINT_ERROR("received illegal SRS type %d\n", orig->srs_type.present);
      break;
  }

  return cp;
}

/**
 * @brief F1 positioning activation request equality check
 */
bool eq_positioning_activation_req(const f1ap_positioning_activation_req_t *a, const f1ap_positioning_activation_req_t *b)
{
  _F1_EQ_CHECK_INT(a->gNB_CU_ue_id, b->gNB_CU_ue_id);
  _F1_EQ_CHECK_INT(a->gNB_DU_ue_id, b->gNB_DU_ue_id);
  _F1_EQ_CHECK_INT(a->srs_type.present, b->srs_type.present);

  switch (a->srs_type.present) {
    case F1AP_SRS_TYPE_PR_NOTHING:
      // nothing to check
      break;
    case F1AP_SRS_TYPE_PR_SEMIPERSISTENTSRS:
      _F1_EQ_CHECK_INT(a->srs_type.choice.semipersistentSRS->sRSResourceSetID,
                       b->srs_type.choice.semipersistentSRS->sRSResourceSetID);
      break;
    case F1AP_SRS_TYPE_PR_APERIODICSRS:
      _F1_EQ_CHECK_INT(a->srs_type.choice.aperiodicSRS->aperiodic, b->srs_type.choice.aperiodicSRS->aperiodic);
      break;
    default:
      PRINT_ERROR("received illegal SRS type %d\n", a->srs_type.present);
      break;
  }

  return true;
}

/**
 * @brief Free Allocated F1 activation request
 */
void free_positioning_activation_req(f1ap_positioning_activation_req_t *msg)
{
  DevAssert(msg != NULL);

  switch (msg->srs_type.present) {
    case F1AP_SRS_TYPE_PR_NOTHING:
      // nothing to free
      return;
    case F1AP_SRS_TYPE_PR_SEMIPERSISTENTSRS:
      free(msg->srs_type.choice.semipersistentSRS);
      break;
    case F1AP_SRS_TYPE_PR_APERIODICSRS:
      free(msg->srs_type.choice.aperiodicSRS);
      break;
    default:
      PRINT_ERROR("received illegal SRS type %d\n", msg->srs_type.present);
      break;
  }
}

/**
 * @brief Encode F1 positioning activation response to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_activation_resp(const f1ap_positioning_activation_resp_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_successfulOutcome;
  asn1cCalloc(pdu->choice.successfulOutcome, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningActivation;
  tmp->criticality = F1AP_Criticality_reject;
  tmp->value.present = F1AP_SuccessfulOutcome__value_PR_PositioningActivationResponse;
  F1AP_PositioningActivationResponse_t *out = &tmp->value.choice.PositioningActivationResponse;

  /* mandatory : GNB_CU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningActivationResponseIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningActivationResponseIEs__value_PR_GNB_CU_UE_F1AP_ID;
  ie1->value.choice.GNB_CU_UE_F1AP_ID = msg->gNB_CU_ue_id;

  /* mandatory : GNB_DU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningActivationResponseIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningActivationResponseIEs__value_PR_GNB_DU_UE_F1AP_ID;
  ie2->value.choice.GNB_DU_UE_F1AP_ID = msg->gNB_DU_ue_id;

  return pdu;
}

/**
 * @brief Decode F1 positioning activation response
 */
bool decode_positioning_activation_resp(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_activation_resp_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningActivationResponse_t *in = &pdu->choice.successfulOutcome->value.choice.PositioningActivationResponse;
  F1AP_PositioningActivationResponseIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningActivationResponseIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningActivationResponseIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID,
                   true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningActivationResponseIEs__value_PR_GNB_CU_UE_F1AP_ID);
        out->gNB_CU_ue_id = ie->value.choice.GNB_CU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningActivationResponseIEs__value_PR_GNB_DU_UE_F1AP_ID);
        out->gNB_DU_ue_id = ie->value.choice.GNB_DU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_SystemFrameNumber:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      case F1AP_ProtocolIE_ID_id_SlotNumber:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      case F1AP_ProtocolIE_ID_id_CriticalityDiagnostics:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 positioning activation response deep copy
 */
f1ap_positioning_activation_resp_t cp_positioning_activation_resp(const f1ap_positioning_activation_resp_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_positioning_activation_resp_t cp = {
      .gNB_CU_ue_id = orig->gNB_CU_ue_id,
      .gNB_DU_ue_id = orig->gNB_DU_ue_id,
  };

  return cp;
}

/**
 * @brief F1 positioning activation response equality check
 */
bool eq_positioning_activation_resp(const f1ap_positioning_activation_resp_t *a, const f1ap_positioning_activation_resp_t *b)
{
  _F1_EQ_CHECK_INT(a->gNB_CU_ue_id, b->gNB_CU_ue_id);
  _F1_EQ_CHECK_INT(a->gNB_DU_ue_id, b->gNB_DU_ue_id);

  return true;
}

/**
 * @brief Free Allocated F1 positioning activation response
 */
void free_positioning_activation_resp(f1ap_positioning_activation_resp_t *msg)
{
  // nothing to free
}

/**
 * @brief Encode F1 positioning activation failure to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_activation_failure(const f1ap_positioning_activation_failure_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_unsuccessfulOutcome;
  asn1cCalloc(pdu->choice.unsuccessfulOutcome, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningActivation;
  tmp->criticality = F1AP_Criticality_reject;
  tmp->value.present = F1AP_UnsuccessfulOutcome__value_PR_PositioningActivationFailure;
  F1AP_PositioningActivationFailure_t *out = &tmp->value.choice.PositioningActivationFailure;

  /* mandatory : GNB_CU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningActivationFailureIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningActivationFailureIEs__value_PR_GNB_CU_UE_F1AP_ID;
  ie1->value.choice.GNB_CU_UE_F1AP_ID = msg->gNB_CU_ue_id;

  /* mandatory : GNB_DU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningActivationFailureIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningActivationFailureIEs__value_PR_GNB_DU_UE_F1AP_ID;
  ie2->value.choice.GNB_DU_UE_F1AP_ID = msg->gNB_DU_ue_id;

  /* mandatory : Cause */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningActivationFailureIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_Cause;
  ie3->criticality = F1AP_Criticality_ignore;
  ie3->value.present = F1AP_PositioningActivationFailureIEs__value_PR_Cause;
  ie3->value.choice.Cause = encode_f1ap_cause(msg->cause, msg->cause_value);

  return pdu;
}

/**
 * @brief Decode F1 positioning activation failure
 */
bool decode_positioning_activation_failure(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_activation_failure_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningActivationFailure_t *in = &pdu->choice.unsuccessfulOutcome->value.choice.PositioningActivationFailure;
  F1AP_PositioningActivationFailureIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningActivationFailureIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningActivationFailureIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningActivationFailureIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_Cause, true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningActivationFailureIEs__value_PR_GNB_CU_UE_F1AP_ID);
        out->gNB_CU_ue_id = ie->value.choice.GNB_CU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningActivationFailureIEs__value_PR_GNB_DU_UE_F1AP_ID);
        out->gNB_DU_ue_id = ie->value.choice.GNB_DU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_Cause:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningActivationFailureIEs__value_PR_Cause);
        _F1_CHECK_EXP(decode_f1ap_cause(ie->value.choice.Cause, &out->cause, &out->cause_value));
        break;
      case F1AP_ProtocolIE_ID_id_CriticalityDiagnostics:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 positioning activation failure deep copy
 */
f1ap_positioning_activation_failure_t cp_positioning_activation_failure(const f1ap_positioning_activation_failure_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_positioning_activation_failure_t cp = {
      .gNB_CU_ue_id = orig->gNB_CU_ue_id,
      .gNB_DU_ue_id = orig->gNB_DU_ue_id,
      .cause = orig->cause,
      .cause_value = orig->cause_value,
  };

  return cp;
}

/**
 * @brief F1 positioning activation failure equality check
 */
bool eq_positioning_activation_failure(const f1ap_positioning_activation_failure_t *a,
                                       const f1ap_positioning_activation_failure_t *b)
{
  _F1_EQ_CHECK_INT(a->gNB_CU_ue_id, b->gNB_CU_ue_id);
  _F1_EQ_CHECK_INT(a->gNB_DU_ue_id, b->gNB_DU_ue_id);
  _F1_EQ_CHECK_INT(a->cause, b->cause);
  _F1_EQ_CHECK_LONG(a->cause_value, b->cause_value);

  return true;
}

/**
 * @brief Free Allocated F1 positioning activation failure
 */
void free_positioning_activation_failure(f1ap_positioning_activation_failure_t *msg)
{
  // nothing to free
}

/**
 * @brief Encode F1 positioning deactivation to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_deactivation(const f1ap_positioning_deactivation_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_initiatingMessage;
  asn1cCalloc(pdu->choice.initiatingMessage, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningDeactivation;
  tmp->criticality = F1AP_Criticality_ignore;
  tmp->value.present = F1AP_InitiatingMessage__value_PR_PositioningDeactivation;
  F1AP_PositioningDeactivation_t *out = &tmp->value.choice.PositioningDeactivation;

  /* mandatory : GNB_CU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningDeactivationIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningDeactivationIEs__value_PR_GNB_CU_UE_F1AP_ID;
  ie1->value.choice.GNB_CU_UE_F1AP_ID = msg->gNB_CU_ue_id;

  /* mandatory : GNB_DU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningDeactivationIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningDeactivationIEs__value_PR_GNB_DU_UE_F1AP_ID;
  ie2->value.choice.GNB_DU_UE_F1AP_ID = msg->gNB_DU_ue_id;

  /* mandatory : CHOICE ABORT TRANSMISSION */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningDeactivationIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_AbortTransmission;
  ie3->criticality = F1AP_Criticality_ignore;
  ie3->value.present = F1AP_PositioningDeactivationIEs__value_PR_AbortTransmission;
  encode_f1ap_abort_transmission(&ie3->value.choice.AbortTransmission, &msg->abort_transmission);

  return pdu;
}

/**
 * @brief Decode F1 positioning deactivation
 */
bool decode_positioning_deactivation(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_deactivation_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningDeactivation_t *in = &pdu->choice.initiatingMessage->value.choice.PositioningDeactivation;
  F1AP_PositioningDeactivationIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningDeactivationIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID, true);
  F1AP_LIB_FIND_IE(F1AP_PositioningDeactivationIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID, true);
  F1AP_LIB_FIND_IE(F1AP_PositioningDeactivationIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_AbortTransmission, true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningDeactivationIEs__value_PR_GNB_CU_UE_F1AP_ID);
        out->gNB_CU_ue_id = ie->value.choice.GNB_CU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningDeactivationIEs__value_PR_GNB_DU_UE_F1AP_ID);
        out->gNB_DU_ue_id = ie->value.choice.GNB_DU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_AbortTransmission:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningDeactivationIEs__value_PR_AbortTransmission);
        _F1_CHECK_EXP(decode_f1ap_abort_transmission(&ie->value.choice.AbortTransmission, &out->abort_transmission));
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 positioning deactivation deep copy
 */
f1ap_positioning_deactivation_t cp_positioning_deactivation(const f1ap_positioning_deactivation_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_positioning_deactivation_t cp = {
      .gNB_CU_ue_id = orig->gNB_CU_ue_id,
      .gNB_DU_ue_id = orig->gNB_DU_ue_id,
      .abort_transmission.present = orig->abort_transmission.present,
  };
  // do this properly abort mission
  switch (orig->abort_transmission.present) {
    case F1AP_ABORT_TRANSMISSION_PR_NOTHING:
      // nothing to copy
      break;
    case F1AP_ABORT_TRANSMISSION_PR_SRSRESOURCESETID:
      cp.abort_transmission.choice.sRSResourceSetID = orig->abort_transmission.choice.sRSResourceSetID;
      break;
    case F1AP_ABORT_TRANSMISSION_PR_RELEASEALL:
      cp.abort_transmission.choice.releaseALL = orig->abort_transmission.choice.releaseALL;
      break;
    default:
      PRINT_ERROR("received illegal Abort Transmission value %d\n", orig->abort_transmission.present);
      break;
  }

  return cp;
}

/**
 * @brief F1 positioning deactivation equality check
 */
bool eq_positioning_deactivation(const f1ap_positioning_deactivation_t *a, const f1ap_positioning_deactivation_t *b)
{
  _F1_EQ_CHECK_INT(a->gNB_CU_ue_id, b->gNB_CU_ue_id);
  _F1_EQ_CHECK_INT(a->gNB_DU_ue_id, b->gNB_DU_ue_id);
  _F1_EQ_CHECK_INT(a->abort_transmission.present, b->abort_transmission.present);
  switch (a->abort_transmission.present) {
    case F1AP_ABORT_TRANSMISSION_PR_NOTHING:
      // nothing to check
      break;
    case F1AP_ABORT_TRANSMISSION_PR_SRSRESOURCESETID:
      _F1_EQ_CHECK_INT(a->abort_transmission.choice.sRSResourceSetID, b->abort_transmission.choice.sRSResourceSetID);
      break;
    case F1AP_ABORT_TRANSMISSION_PR_RELEASEALL:
      _F1_EQ_CHECK_INT(a->abort_transmission.choice.releaseALL, b->abort_transmission.choice.releaseALL);
      break;
    default:
      PRINT_ERROR("received illegal Abort Transmission value %d\n", a->abort_transmission.present);
      break;
  }

  return true;
}

/**
 * @brief Free Allocated F1 positioning activation failure
 */
void free_positioning_deactivation(f1ap_positioning_deactivation_t *msg)
{
  // nothing to free
}

/**
 * @brief Encode F1 positioning information update to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_information_update(const f1ap_positioning_information_update_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_initiatingMessage;
  asn1cCalloc(pdu->choice.initiatingMessage, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningInformationUpdate;
  tmp->criticality = F1AP_Criticality_ignore;
  tmp->value.present = F1AP_InitiatingMessage__value_PR_PositioningInformationUpdate;
  F1AP_PositioningInformationUpdate_t *out = &tmp->value.choice.PositioningInformationUpdate;

  /* mandatory : GNB_CU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningInformationUpdateIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningInformationUpdateIEs__value_PR_GNB_CU_UE_F1AP_ID;
  ie1->value.choice.GNB_CU_UE_F1AP_ID = msg->gNB_CU_ue_id;

  /* mandatory : GNB_DU_UE_F1AP_ID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningInformationUpdateIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningInformationUpdateIEs__value_PR_GNB_DU_UE_F1AP_ID;
  ie2->value.choice.GNB_DU_UE_F1AP_ID = msg->gNB_DU_ue_id;

  /* optional : SRSConfiguration */
  if (msg->srs_configuration) {
    asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningInformationUpdateIEs_t, ie3);
    ie3->id = F1AP_ProtocolIE_ID_id_SRSConfiguration;
    ie3->criticality = F1AP_Criticality_ignore;
    ie3->value.present = F1AP_PositioningInformationUpdateIEs__value_PR_SRSConfiguration;

    uint32_t srs_carrier_list_len = msg->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    for (int i = 0; i < srs_carrier_list_len; i++) {
      asn1cSequenceAdd(ie3->value.choice.SRSConfiguration.sRSCarrier_List.list,
                       F1AP_SRSCarrier_List_Item_t,
                       f1_srs_carrier_list_item);
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item = &msg->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      encode_srs_carrier_list(f1_srs_carrier_list_item, srs_carrier_list_item);
    }
  }

  return pdu;
}

/**
 * @brief Decode F1 positioning information update
 */
bool decode_positioning_information_update(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_information_update_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningInformationUpdate_t *in = &pdu->choice.initiatingMessage->value.choice.PositioningInformationUpdate;
  F1AP_PositioningInformationUpdateIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningInformationUpdateIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningInformationUpdateIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningInformationUpdateIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_SRSConfiguration,
                   false);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_gNB_CU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningInformationUpdateIEs__value_PR_GNB_CU_UE_F1AP_ID);
        out->gNB_CU_ue_id = ie->value.choice.GNB_CU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_gNB_DU_UE_F1AP_ID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningInformationUpdateIEs__value_PR_GNB_DU_UE_F1AP_ID);
        out->gNB_DU_ue_id = ie->value.choice.GNB_DU_UE_F1AP_ID;
        break;
      case F1AP_ProtocolIE_ID_id_SRSConfiguration:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningInformationUpdateIEs__value_PR_SRSConfiguration);
        out->srs_configuration = calloc_or_fail(1, sizeof(*out->srs_configuration));
        uint32_t srs_carrier_list_len = ie->value.choice.SRSConfiguration.sRSCarrier_List.list.count;
        AssertError(srs_carrier_list_len > 0, return false, "at least 1 SRS carrier list must be present");
        out->srs_configuration->srs_carrier_list.srs_carrier_list_length = srs_carrier_list_len;
        out->srs_configuration->srs_carrier_list.srs_carrier_list_item =
            calloc_or_fail(srs_carrier_list_len, sizeof(*out->srs_configuration->srs_carrier_list.srs_carrier_list_item));
        for (int i = 0; i < srs_carrier_list_len; i++) {
          F1AP_SRSCarrier_List_Item_t *f1_srs_carrier_list_item = ie->value.choice.SRSConfiguration.sRSCarrier_List.list.array[i];
          f1ap_srs_carrier_list_item_t *srs_carrier_list_item = &out->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
          decode_srs_carrier_list(f1_srs_carrier_list_item, srs_carrier_list_item);
        }
        break;
      case F1AP_ProtocolIE_ID_id_SFNInitialisationTime:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 positioning information update deep copy
 */
f1ap_positioning_information_update_t cp_positioning_information_update(const f1ap_positioning_information_update_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_positioning_information_update_t cp = {
      .gNB_CU_ue_id = orig->gNB_CU_ue_id,
      .gNB_DU_ue_id = orig->gNB_DU_ue_id,
  };

  /* optional: SRS Configuration */
  if (orig->srs_configuration) {
    cp.srs_configuration = calloc_or_fail(1, sizeof(*cp.srs_configuration));
    uint32_t srs_carrier_list_len = orig->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    cp.srs_configuration->srs_carrier_list.srs_carrier_list_length = srs_carrier_list_len;
    cp.srs_configuration->srs_carrier_list.srs_carrier_list_item =
        calloc_or_fail(srs_carrier_list_len, sizeof(*cp.srs_configuration->srs_carrier_list.srs_carrier_list_item));
    for (int i = 0; i < srs_carrier_list_len; i++) {
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_orig =
          &orig->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_cp = &cp.srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      cp_srs_carrier_list(srs_carrier_list_item_cp, srs_carrier_list_item_orig);
    }
  }

  return cp;
}

/**
 * @brief F1 positioning information update equality check
 */
bool eq_positioning_information_update(const f1ap_positioning_information_update_t *a,
                                       const f1ap_positioning_information_update_t *b)
{
  _F1_EQ_CHECK_INT(a->gNB_CU_ue_id, b->gNB_CU_ue_id);
  _F1_EQ_CHECK_INT(a->gNB_DU_ue_id, b->gNB_DU_ue_id);

  /* optional: SRS Configuration */
  if ((a->srs_configuration == NULL) != (b->srs_configuration == NULL)) {
    return false;
  }
  if (a->srs_configuration) {
    uint32_t srs_carrier_list_len = a->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    _F1_EQ_CHECK_INT(b->srs_configuration->srs_carrier_list.srs_carrier_list_length, srs_carrier_list_len);
    for (int i = 0; i < srs_carrier_list_len; i++) {
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_a = &a->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_b = &b->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      _F1_CHECK_EXP(eq_srs_carrier_list(srs_carrier_list_item_a, srs_carrier_list_item_b));
    }
  }

  return true;
}

/**
 * @brief Free Allocated F1 positioning information update
 */
void free_positioning_information_update(f1ap_positioning_information_update_t *msg)
{
  /* optional: SRS Configuration */
  if (msg->srs_configuration) {
    uint32_t srs_carrier_list_len = msg->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    for (int i = 0; i < srs_carrier_list_len; i++) {
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item = &msg->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      free(srs_carrier_list_item->uplink_channel_bw_per_scs_list.scs_specific_carrier);

      f1ap_active_ul_bwp_t *active_ul_bwp = &srs_carrier_list_item->active_ul_bwp;
      f1ap_srs_config_t *sRSConfig = &active_ul_bwp->sRSConfig;
      if (sRSConfig->sRSResource_List) {
        f1ap_srs_resource_list_t *srs_resource_list = sRSConfig->sRSResource_List;
        free(srs_resource_list->srs_resource);
        free(sRSConfig->sRSResource_List);
      }
      if (sRSConfig->posSRSResource_List) {
        f1ap_pos_srs_resource_list_t *pos_srs_resource_list = sRSConfig->posSRSResource_List;
        free(pos_srs_resource_list->pos_srs_resource_item);
        free(sRSConfig->posSRSResource_List);
      }
      if (sRSConfig->sRSResourceSet_List) {
        f1ap_srs_resource_set_list_t *srs_resource_set_list = sRSConfig->sRSResourceSet_List;
        uint32_t srs_resource_set_list_length = srs_resource_set_list->srs_resource_set_list_length;
        for (int j = 0; j < srs_resource_set_list_length; j++) {
          f1ap_srs_resource_set_t *srs_resource_set = &srs_resource_set_list->srs_resource_set[j];
          free(srs_resource_set->sRSResourceID_List.srs_resource_id);
        }
        free(srs_resource_set_list->srs_resource_set);
        free(sRSConfig->sRSResourceSet_List);
      }
      if (sRSConfig->posSRSResourceSet_List) {
        f1ap_pos_srs_resource_set_list_t *pos_srs_resource_set_list = sRSConfig->posSRSResourceSet_List;
        uint32_t pos_srs_resource_set_list_length = pos_srs_resource_set_list->pos_srs_resource_set_list_length;
        for (int j = 0; j < pos_srs_resource_set_list_length; j++) {
          f1ap_pos_srs_resource_set_item_t *pos_srs_resource_set = &pos_srs_resource_set_list->pos_srs_resource_set_item[j];
          free(pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id);
        }
        free(pos_srs_resource_set_list->pos_srs_resource_set_item);
        free(sRSConfig->posSRSResourceSet_List);
      }
    }
    free(msg->srs_configuration->srs_carrier_list.srs_carrier_list_item);
    free(msg->srs_configuration);
  }
}

/**
 * @brief Encode F1 TRP information request to ASN.1
 */
F1AP_F1AP_PDU_t *encode_trp_information_req(const f1ap_trp_information_req_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_initiatingMessage;
  asn1cCalloc(pdu->choice.initiatingMessage, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_TRPInformationExchange;
  tmp->criticality = F1AP_Criticality_reject;
  tmp->value.present = F1AP_InitiatingMessage__value_PR_TRPInformationRequest;
  F1AP_TRPInformationRequest_t *out = &tmp->value.choice.TRPInformationRequest;

  /* mandatory : TransactionID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_TRPInformationRequestIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_TransactionID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_TRPInformationRequestIEs__value_PR_TransactionID;
  ie1->value.choice.TransactionID = msg->transaction_id;

  /* TRPList */
  if (msg->has_trp_list) {
    asn1cSequenceAdd(out->protocolIEs.list, F1AP_TRPInformationRequestIEs_t, ie2);
    ie2->id = F1AP_ProtocolIE_ID_id_TRPList;
    ie2->criticality = F1AP_Criticality_ignore;
    ie2->value.present = F1AP_TRPInformationRequestIEs__value_PR_TRPList;
    for (int i = 0; i < msg->trp_list.trp_list_length; i++) {
      // mandatory : TRP List Item (M)
      asn1cSequenceAdd(ie2->value.choice.TRPList.list, F1AP_TRPListItem_t, trplistitem);
      trplistitem->tRPID = msg->trp_list.TRPListItem[i].tRPID;
    }
  }

  /* mandatory : TRPInformationTypeList */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_TRPInformationRequestIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_TRPInformationTypeListTRPReq;
  ie3->criticality = F1AP_Criticality_reject;
  ie3->value.present = F1AP_TRPInformationRequestIEs__value_PR_TRPInformationTypeListTRPReq;
  for (int i = 0; i < msg->trp_information_type_list.trp_information_type_list_length; i++) {
    // TRPInformationTypeItem (M)
    asn1cSequenceAdd(ie3->value.choice.TRPInformationTypeListTRPReq.list, F1AP_TRPInformationTypeItemTRPReq_t, trpinfotypeitem);
    trpinfotypeitem->id = F1AP_ProtocolIE_ID_id_TRPInformationTypeItem;
    trpinfotypeitem->criticality = F1AP_Criticality_reject;
    trpinfotypeitem->value.present = F1AP_TRPInformationTypeItemTRPReq__value_PR_TRPInformationTypeItem;
    trpinfotypeitem->value.choice.TRPInformationTypeItem =
        msg->trp_information_type_list.trp_information_type_item[i].TRPInformationTypeItem;
  }

  return pdu;
}

/**
 * @brief Decode F1 TRP information request
 */
bool decode_trp_information_req(const F1AP_F1AP_PDU_t *pdu, f1ap_trp_information_req_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_TRPInformationRequest_t *in = &pdu->choice.initiatingMessage->value.choice.TRPInformationRequest;
  F1AP_TRPInformationRequestIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_TRPInformationRequestIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_TransactionID, true);
  F1AP_LIB_FIND_IE(F1AP_TRPInformationRequestIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_TRPList, true);
  F1AP_LIB_FIND_IE(F1AP_TRPInformationRequestIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_TRPInformationTypeListTRPReq,
                   true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_TransactionID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_TRPInformationRequestIEs__value_PR_TransactionID);
        out->transaction_id = ie->value.choice.TransactionID;
        break;
      case F1AP_ProtocolIE_ID_id_TRPList:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_TRPInformationRequestIEs__value_PR_TRPList);
        out->has_trp_list = true;
        uint32_t trp_list_length = ie->value.choice.TRPList.list.count;
        AssertError(trp_list_length > 0, return false, "at least 1 TRP must be present");
        out->trp_list.trp_list_length = trp_list_length;
        out->trp_list.TRPListItem = calloc_or_fail(trp_list_length, sizeof(*out->trp_list.TRPListItem));
        for (int i = 0; i < trp_list_length; i++) {
          out->trp_list.TRPListItem[i].tRPID = ie->value.choice.TRPList.list.array[i]->tRPID;
        }
        break;
      case F1AP_ProtocolIE_ID_id_TRPInformationTypeListTRPReq:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_TRPInformationRequestIEs__value_PR_TRPInformationTypeListTRPReq);
        uint8_t trp_info_type_list_length = ie->value.choice.TRPInformationTypeListTRPReq.list.count;
        AssertError(trp_info_type_list_length > 0, return false, "at least 1 TRP Information Type must be present");
        out->trp_information_type_list.trp_information_type_list_length = trp_info_type_list_length;
        f1ap_trp_information_type_item_t *trp_info_type_item =
            calloc_or_fail(trp_info_type_list_length, sizeof(*trp_info_type_item));
        out->trp_information_type_list.trp_information_type_item = trp_info_type_item;
        for (int i = 0; i < trp_info_type_list_length; i++) {
          F1AP_TRPInformationTypeItemTRPReq_t *f1_trpinfotypeitem =
              (F1AP_TRPInformationTypeItemTRPReq_t *)ie->value.choice.TRPInformationTypeListTRPReq.list.array[i];
          _F1_EQ_CHECK_LONG(f1_trpinfotypeitem->id, F1AP_ProtocolIE_ID_id_TRPInformationTypeItem);
          _F1_EQ_CHECK_INT(f1_trpinfotypeitem->value.present, F1AP_TRPInformationTypeItemTRPReq__value_PR_TRPInformationTypeItem);
          trp_info_type_item[i].TRPInformationTypeItem = f1_trpinfotypeitem->value.choice.TRPInformationTypeItem;
        }
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 TRP information request deep copy
 */
f1ap_trp_information_req_t cp_trp_information_req(const f1ap_trp_information_req_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_trp_information_req_t cp = {
      .transaction_id = orig->transaction_id,
      .has_trp_list = orig->has_trp_list,
  };

  if (orig->has_trp_list) {
    uint32_t trp_list_length = orig->trp_list.trp_list_length;
    cp.trp_list.trp_list_length = trp_list_length;
    cp.trp_list.TRPListItem = calloc_or_fail(trp_list_length, sizeof(*cp.trp_list.TRPListItem));
    for (int i = 0; i < trp_list_length; i++) {
      cp.trp_list.TRPListItem[i].tRPID = orig->trp_list.TRPListItem[i].tRPID;
    }
  }

  uint8_t trp_info_type_list_length = orig->trp_information_type_list.trp_information_type_list_length;
  cp.trp_information_type_list.trp_information_type_list_length = trp_info_type_list_length;
  cp.trp_information_type_list.trp_information_type_item =
      calloc_or_fail(trp_info_type_list_length, sizeof(*cp.trp_information_type_list.trp_information_type_item));
  for (int i = 0; i < trp_info_type_list_length; i++) {
    cp.trp_information_type_list.trp_information_type_item[i].TRPInformationTypeItem =
        orig->trp_information_type_list.trp_information_type_item[i].TRPInformationTypeItem;
  }

  return cp;
}

/**
 * @brief F1 TRP information request equality check
 */
bool eq_trp_information_req(const f1ap_trp_information_req_t *a, const f1ap_trp_information_req_t *b)
{
  _F1_EQ_CHECK_INT(a->transaction_id, b->transaction_id);
  _F1_EQ_CHECK_INT(a->has_trp_list, b->has_trp_list);
  if (a->has_trp_list) {
    _F1_EQ_CHECK_INT(a->trp_list.trp_list_length, b->trp_list.trp_list_length);
    for (int i = 0; i < a->trp_list.trp_list_length; i++) {
      _F1_EQ_CHECK_INT(a->trp_list.TRPListItem[i].tRPID, b->trp_list.TRPListItem[i].tRPID);
    }
  }

  _F1_EQ_CHECK_INT(a->trp_information_type_list.trp_information_type_list_length,
                   b->trp_information_type_list.trp_information_type_list_length);
  for (int i = 0; i < a->trp_information_type_list.trp_information_type_list_length; i++) {
    _F1_EQ_CHECK_INT(a->trp_information_type_list.trp_information_type_item[i].TRPInformationTypeItem,
                     b->trp_information_type_list.trp_information_type_item[i].TRPInformationTypeItem);
  }

  return true;
}

/**
 * @brief Free Allocated F1 TRP information request
 */
void free_trp_information_req(f1ap_trp_information_req_t *msg)
{
  if (msg->has_trp_list) {
    free(msg->trp_list.TRPListItem);
  }
  free(msg->trp_information_type_list.trp_information_type_item);
}

/**
 * @brief Encode F1 TRP information response to ASN.1
 */
F1AP_F1AP_PDU_t *encode_trp_information_resp(const f1ap_trp_information_resp_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_successfulOutcome;
  asn1cCalloc(pdu->choice.successfulOutcome, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_TRPInformationExchange;
  tmp->criticality = F1AP_Criticality_reject;
  tmp->value.present = F1AP_SuccessfulOutcome__value_PR_TRPInformationResponse;
  F1AP_TRPInformationResponse_t *out = &tmp->value.choice.TRPInformationResponse;

  /* mandatory : TransactionID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_TRPInformationResponseIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_TransactionID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_TRPInformationResponseIEs__value_PR_TransactionID;
  ie1->value.choice.TransactionID = msg->transaction_id;

  /* mandatory : TRPInformationList */
  // Supported : NR PCI, NG-RAN CGI, NR ARFCN, Geogarphical Coordinates
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_TRPInformationResponseIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_TRPInformationListTRPResp;
  ie3->criticality = F1AP_Criticality_ignore;
  ie3->value.present = F1AP_TRPInformationResponseIEs__value_PR_TRPInformationListTRPResp;
  uint32_t trp_info_item_len = msg->trp_information_list.trp_information_item_length;
  for (int i = 0; i < trp_info_item_len; i++) {
    // TRPInformationItem (M)
    asn1cSequenceAdd(ie3->value.choice.TRPInformationListTRPResp.list, F1AP_TRPInformationItemTRPResp_t, trpinfolist);
    trpinfolist->id = F1AP_ProtocolIE_ID_id_TRPInformationItem;
    trpinfolist->criticality = F1AP_Criticality_ignore;
    trpinfolist->value.present = F1AP_TRPInformationItemTRPResp__value_PR_TRPInformationItem;
    F1AP_TRPInformationItem_t *trp_info_item = &trpinfolist->value.choice.TRPInformationItem;
    F1AP_TRPInformation_t *trp_info = &trp_info_item->tRPInformation;
    f1ap_trp_information_t *tRPInformation = &msg->trp_information_list.trp_information_item[i].tRPInformation;
    trp_info->tRPID = tRPInformation->tRPID;

    f1ap_trp_information_type_response_list_t *tRPInformationTypeResponseList = &tRPInformation->tRPInformationTypeResponseList;
    uint8_t trp_info_type_resp_item_len = tRPInformationTypeResponseList->trp_information_type_response_item_length;

    for (int j = 0; j < trp_info_type_resp_item_len; j++) {
      asn1cSequenceAdd(trp_info->tRPInformationTypeResponseList, F1AP_TRPInformationTypeResponseItem_t, trp_info_type_resp_item);
      encode_trp_info_type_response_item(trp_info_type_resp_item,
                                         &tRPInformationTypeResponseList->trp_information_type_response_item[j]);
    }
  }

  return pdu;
}

/**
 * @brief Decode F1 TRP information response
 */
bool decode_trp_information_resp(const F1AP_F1AP_PDU_t *pdu, f1ap_trp_information_resp_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_TRPInformationResponse_t *in = &pdu->choice.successfulOutcome->value.choice.TRPInformationResponse;
  F1AP_TRPInformationResponseIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_TRPInformationResponseIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_TransactionID, true);
  F1AP_LIB_FIND_IE(F1AP_TRPInformationResponseIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_TRPInformationListTRPResp,
                   true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_TransactionID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_TRPInformationResponseIEs__value_PR_TransactionID);
        out->transaction_id = ie->value.choice.TransactionID;
        break;
      case F1AP_ProtocolIE_ID_id_TRPInformationListTRPResp:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_TRPInformationResponseIEs__value_PR_TRPInformationListTRPResp);
        uint32_t trp_info_item_length = ie->value.choice.TRPInformationListTRPResp.list.count;
        AssertError(trp_info_item_length > 0, return false, "at least 1 TRP Information Item must be present");
        out->trp_information_list.trp_information_item_length = trp_info_item_length;
        f1ap_trp_information_item_t *trp_info_item = calloc_or_fail(trp_info_item_length, sizeof(*trp_info_item));
        out->trp_information_list.trp_information_item = trp_info_item;
        for (int i = 0; i < trp_info_item_length; i++) {
          F1AP_TRPInformationItemTRPResp_t *f1_trpinfolist =
              (F1AP_TRPInformationItemTRPResp_t *)ie->value.choice.TRPInformationListTRPResp.list.array[i];
          _F1_EQ_CHECK_LONG(f1_trpinfolist->id, F1AP_ProtocolIE_ID_id_TRPInformationItem);
          _F1_EQ_CHECK_INT(f1_trpinfolist->value.present, F1AP_TRPInformationItemTRPResp__value_PR_TRPInformationItem);
          F1AP_TRPInformationItem_t *f1_trp_info_item = &f1_trpinfolist->value.choice.TRPInformationItem;
          F1AP_TRPInformation_t *f1_trp_info = &f1_trp_info_item->tRPInformation;
          trp_info_item[i].tRPInformation.tRPID = f1_trp_info->tRPID;

          F1AP_TRPInformationTypeResponseList_t *f1_trp_info_type_resp_list =
              (F1AP_TRPInformationTypeResponseList_t *)&f1_trp_info->tRPInformationTypeResponseList;

          uint8_t trp_info_type_resp_item_len = f1_trp_info_type_resp_list->list.count;
          AssertError(trp_info_type_resp_item_len > 0,
                      return false,
                      "at least 1 TRP Information type response Item must be present");
          trp_info_item[i].tRPInformation.tRPInformationTypeResponseList.trp_information_type_response_item_length =
              trp_info_type_resp_item_len;

          f1ap_trp_information_type_response_item_t *trp_info_type_resp_item =
              calloc_or_fail(trp_info_type_resp_item_len, sizeof(*trp_info_type_resp_item));
          trp_info_item[i].tRPInformation.tRPInformationTypeResponseList.trp_information_type_response_item =
              trp_info_type_resp_item;
          for (int j = 0; j < trp_info_type_resp_item_len; j++) {
            _F1_CHECK_EXP(
                decode_trp_info_type_response_item(f1_trp_info_type_resp_list->list.array[j], &trp_info_type_resp_item[j]));
          }
        }
        break;
      case F1AP_ProtocolIE_ID_id_CriticalityDiagnostics:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 TRP information response deep copy
 */
f1ap_trp_information_resp_t cp_trp_information_resp(const f1ap_trp_information_resp_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_trp_information_resp_t cp = {
      .transaction_id = orig->transaction_id,
  };

  uint32_t trp_info_item_length = orig->trp_information_list.trp_information_item_length;
  AssertFatal(trp_info_item_length > 0, "at least 1 TRP Information Item must be present\n");
  cp.trp_information_list.trp_information_item_length = trp_info_item_length;
  cp.trp_information_list.trp_information_item =
      calloc_or_fail(trp_info_item_length, sizeof(*cp.trp_information_list.trp_information_item));

  f1ap_trp_information_item_t *trp_information_item_cp = cp.trp_information_list.trp_information_item;
  f1ap_trp_information_item_t *trp_information_item_orig = orig->trp_information_list.trp_information_item;

  for (int i = 0; i < trp_info_item_length; i++) {
    uint8_t trp_info_type_resp_item_len =
        trp_information_item_orig[i].tRPInformation.tRPInformationTypeResponseList.trp_information_type_response_item_length;
    AssertFatal(trp_info_type_resp_item_len > 0, "at least 1 TRP Information type response Item must be present\n");

    f1ap_trp_information_t *tRPInformation_cp = &trp_information_item_cp[i].tRPInformation;
    f1ap_trp_information_t *tRPInformation_orig = &trp_information_item_orig[i].tRPInformation;
    tRPInformation_cp->tRPID = tRPInformation_orig->tRPID;

    f1ap_trp_information_type_response_list_t *tRPInformationTypeResponseList_cp =
        &tRPInformation_cp->tRPInformationTypeResponseList;
    f1ap_trp_information_type_response_list_t *tRPInformationTypeResponseList_orig =
        &tRPInformation_orig->tRPInformationTypeResponseList;
    tRPInformationTypeResponseList_cp->trp_information_type_response_item_length = trp_info_type_resp_item_len;
    tRPInformationTypeResponseList_cp->trp_information_type_response_item =
        calloc_or_fail(trp_info_type_resp_item_len, sizeof(*tRPInformationTypeResponseList_cp->trp_information_type_response_item));
    for (int j = 0; j < trp_info_type_resp_item_len; j++) {
      bool ret = cp_trp_info_type_response_item(&tRPInformationTypeResponseList_orig->trp_information_type_response_item[j],
                                                &tRPInformationTypeResponseList_cp->trp_information_type_response_item[j]);
      AssertFatal(ret, "copy TRP information type response item failed\n");
    }
  }

  return cp;
}

/**
 * @brief F1 TRP information response equality check
 */
bool eq_trp_information_resp(const f1ap_trp_information_resp_t *a, const f1ap_trp_information_resp_t *b)
{
  _F1_EQ_CHECK_INT(a->transaction_id, b->transaction_id);

  _F1_EQ_CHECK_INT(a->trp_information_list.trp_information_item_length, b->trp_information_list.trp_information_item_length);
  uint32_t trp_info_item_length = a->trp_information_list.trp_information_item_length;
  AssertError(trp_info_item_length > 0, return false, "at least 1 TRP Information Item must be present\n");

  f1ap_trp_information_item_t *trp_information_item_a = a->trp_information_list.trp_information_item;
  f1ap_trp_information_item_t *trp_information_item_b = b->trp_information_list.trp_information_item;

  for (int i = 0; i < trp_info_item_length; i++) {
    f1ap_trp_information_t *tRPInformation_a = &trp_information_item_a[i].tRPInformation;
    f1ap_trp_information_t *tRPInformation_b = &trp_information_item_b[i].tRPInformation;
    _F1_EQ_CHECK_INT(tRPInformation_a->tRPInformationTypeResponseList.trp_information_type_response_item_length,
                     tRPInformation_b->tRPInformationTypeResponseList.trp_information_type_response_item_length);
    uint8_t trp_info_type_resp_item_len =
        tRPInformation_a->tRPInformationTypeResponseList.trp_information_type_response_item_length;
    AssertError(trp_info_type_resp_item_len > 0, return false, "at least 1 TRP Information type response Item must be present\n");
    _F1_EQ_CHECK_INT(tRPInformation_a->tRPID, tRPInformation_b->tRPID);
    for (int j = 0; j < trp_info_type_resp_item_len; j++) {
      _F1_CHECK_EXP(
          eq_trp_info_type_response_item(&tRPInformation_a->tRPInformationTypeResponseList.trp_information_type_response_item[j],
                                         &tRPInformation_b->tRPInformationTypeResponseList.trp_information_type_response_item[j]));
    }
  }

  return true;
}

/**
 * @brief Free Allocated F1 TRP information response
 */
void free_trp_information_resp(f1ap_trp_information_resp_t *msg)
{
  uint32_t trp_info_item_length = msg->trp_information_list.trp_information_item_length;
  for (int i = 0; i < trp_info_item_length; i++) {
    free(msg->trp_information_list.trp_information_item[i]
             .tRPInformation.tRPInformationTypeResponseList.trp_information_type_response_item);
  }
  free(msg->trp_information_list.trp_information_item);
}

/**
 * @brief Encode F1 TRP information failure to ASN.1
 */
F1AP_F1AP_PDU_t *encode_trp_information_failure(const f1ap_trp_information_failure_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_unsuccessfulOutcome;
  asn1cCalloc(pdu->choice.unsuccessfulOutcome, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_TRPInformationExchange;
  tmp->criticality = F1AP_Criticality_reject;
  tmp->value.present = F1AP_UnsuccessfulOutcome__value_PR_TRPInformationFailure;
  F1AP_TRPInformationFailure_t *out = &tmp->value.choice.TRPInformationFailure;

  /* mandatory : TransactionID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_TRPInformationFailureIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_TransactionID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_TRPInformationFailureIEs__value_PR_TransactionID;
  ie1->value.choice.TransactionID = msg->transaction_id;

  /* mandatory : Cause */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_TRPInformationFailureIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_Cause;
  ie3->criticality = F1AP_Criticality_ignore;
  ie3->value.present = F1AP_TRPInformationFailureIEs__value_PR_Cause;
  ie3->value.choice.Cause = encode_f1ap_cause(msg->cause, msg->cause_value);

  return pdu;
}

/**
 * @brief Decode F1 TRP information failure
 */
bool decode_trp_information_failure(const F1AP_F1AP_PDU_t *pdu, f1ap_trp_information_failure_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_TRPInformationFailure_t *in = &pdu->choice.unsuccessfulOutcome->value.choice.TRPInformationFailure;
  F1AP_TRPInformationFailureIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_TRPInformationFailureIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_TransactionID, true);
  F1AP_LIB_FIND_IE(F1AP_TRPInformationFailureIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_Cause, true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_TransactionID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_TRPInformationFailureIEs__value_PR_TransactionID);
        out->transaction_id = ie->value.choice.TransactionID;
        break;
      case F1AP_ProtocolIE_ID_id_Cause:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_TRPInformationFailureIEs__value_PR_Cause);
        _F1_CHECK_EXP(decode_f1ap_cause(ie->value.choice.Cause, &out->cause, &out->cause_value));
        break;
      case F1AP_ProtocolIE_ID_id_CriticalityDiagnostics:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 trp information failure deep copy
 */
f1ap_trp_information_failure_t cp_trp_information_failure(const f1ap_trp_information_failure_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_trp_information_failure_t cp = {
      .transaction_id = orig->transaction_id,
      .cause = orig->cause,
      .cause_value = orig->cause_value,
  };

  return cp;
}

/**
 * @brief F1 trp information failure equality check
 */
bool eq_trp_information_failure(const f1ap_trp_information_failure_t *a, const f1ap_trp_information_failure_t *b)
{
  _F1_EQ_CHECK_INT(a->transaction_id, b->transaction_id);
  _F1_EQ_CHECK_INT(a->cause, b->cause);
  _F1_EQ_CHECK_LONG(a->cause_value, b->cause_value);

  return true;
}

/**
 * @brief Free Allocated F1 trp information failure
 */
void free_trp_information_failure(f1ap_trp_information_failure_t *msg)
{
  // nothing to free
}

/**
 * @brief Encode F1 positioning measurement request to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_measurement_req(const f1ap_positioning_measurement_req_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_initiatingMessage;
  asn1cCalloc(pdu->choice.initiatingMessage, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningMeasurementExchange;
  tmp->criticality = F1AP_Criticality_reject;
  tmp->value.present = F1AP_InitiatingMessage__value_PR_PositioningMeasurementRequest;
  F1AP_PositioningMeasurementRequest_t *out = &tmp->value.choice.PositioningMeasurementRequest;

  /* mandatory : TransactionID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementRequestIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_TransactionID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningMeasurementRequestIEs__value_PR_TransactionID;
  ie1->value.choice.TransactionID = msg->transaction_id;

  /* mandatory : LMF_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementRequestIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_LMF_MeasurementID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningMeasurementRequestIEs__value_PR_LMF_MeasurementID;
  ie2->value.choice.LMF_MeasurementID = msg->lmf_measurement_id;

  /* mandatory : RAN_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementRequestIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_RAN_MeasurementID;
  ie3->criticality = F1AP_Criticality_reject;
  ie3->value.present = F1AP_PositioningMeasurementRequestIEs__value_PR_RAN_MeasurementID;
  ie3->value.choice.RAN_MeasurementID = msg->ran_measurement_id;

  /* TRP Measurement Request List */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementRequestIEs_t, ie4);
  ie4->id = F1AP_ProtocolIE_ID_id_TRP_MeasurementRequestList;
  ie4->criticality = F1AP_Criticality_reject;
  ie4->value.present = F1AP_PositioningMeasurementRequestIEs__value_PR_TRP_MeasurementRequestList;
  for (int i = 0; i < msg->trp_measurement_request_list.trp_measurement_request_list_length; i++) {
    // mandatory : TRP List Item
    asn1cSequenceAdd(ie4->value.choice.TRP_MeasurementRequestList.list, F1AP_TRP_MeasurementRequestItem_t, trp_meas_req_item);
    trp_meas_req_item->tRPID = msg->trp_measurement_request_list.trp_measurement_request_item[i].tRPID;
  }

  /* mandatory : PosReportCharacteristics */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementRequestIEs_t, ie5);
  ie5->id = F1AP_ProtocolIE_ID_id_PosReportCharacteristics;
  ie5->criticality = F1AP_Criticality_reject;
  ie5->value.present = F1AP_PositioningMeasurementRequestIEs__value_PR_PosReportCharacteristics;
  ie5->value.choice.PosReportCharacteristics = msg->pos_report_characteristics;

  /* C : if ReportCharacteristicsPeriodic */
  if (msg->pos_report_characteristics == F1AP_POSREPORTCHARACTERISTICS_PERIODIC) {
    asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementRequestIEs_t, ie6);
    ie6->id = F1AP_ProtocolIE_ID_id_PosMeasurementPeriodicity;
    ie6->criticality = F1AP_Criticality_reject;
    ie6->value.present = F1AP_PositioningMeasurementRequestIEs__value_PR_MeasurementPeriodicity;
    ie6->value.choice.MeasurementPeriodicity = msg->measurement_periodicity;
  }

  /* mandatory : Positioning Measurement Periodicity */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementRequestIEs_t, ie7);
  ie7->id = F1AP_ProtocolIE_ID_id_PosMeasurementQuantities;
  ie7->criticality = F1AP_Criticality_reject;
  ie7->value.present = F1AP_PositioningMeasurementRequestIEs__value_PR_PosMeasurementQuantities;
  for (int i = 0; i < msg->pos_measurement_quantities.pos_measurement_quantities_length; i++) {
    // mandatory: PosMeasurementQuantitiesItem
    asn1cSequenceAdd(ie7->value.choice.PosMeasurementQuantities.list, F1AP_PosMeasurementQuantities_Item_t, pos_meas_quantity_item);
    pos_meas_quantity_item->posMeasurementType =
        msg->pos_measurement_quantities.pos_measurement_quantities_item[i].posMeasurementType;
  }

  /* optional: SRS Configuration */
  if (msg->srs_configuration) {
    asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementRequestIEs_t, ie8);
    ie8->id = F1AP_ProtocolIE_ID_id_SRSConfiguration;
    ie8->criticality = F1AP_Criticality_ignore;
    ie8->value.present = F1AP_PositioningMeasurementRequestIEs__value_PR_SRSConfiguration;

    uint32_t srs_carrier_list_len = msg->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    for (int i = 0; i < srs_carrier_list_len; i++) {
      asn1cSequenceAdd(ie8->value.choice.SRSConfiguration.sRSCarrier_List.list,
                       F1AP_SRSCarrier_List_Item_t,
                       f1_srs_carrier_list_item);
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item = &msg->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      encode_srs_carrier_list(f1_srs_carrier_list_item, srs_carrier_list_item);
    }
  }

  return pdu;
}

/**
 * @brief Decode F1 Positioning Measurement request
 */
bool decode_positioning_measurement_req(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_measurement_req_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningMeasurementRequest_t *in = &pdu->choice.initiatingMessage->value.choice.PositioningMeasurementRequest;
  F1AP_PositioningMeasurementRequestIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementRequestIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_TransactionID, true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementRequestIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_LMF_MeasurementID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementRequestIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_RAN_MeasurementID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementRequestIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_TRP_MeasurementRequestList,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementRequestIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_PosReportCharacteristics,
                   true);
  F1AP_PosReportCharacteristics_t *report_char = &ie->value.choice.PosReportCharacteristics;
  if (*report_char == F1AP_PosReportCharacteristics_periodic) {
    F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementRequestIEs_t,
                     ie,
                     &in->protocolIEs.list,
                     F1AP_ProtocolIE_ID_id_PosMeasurementPeriodicity,
                     true);
  }
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementRequestIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_PosMeasurementQuantities,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementRequestIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_SRSConfiguration,
                   false);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_TransactionID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementRequestIEs__value_PR_TransactionID);
        out->transaction_id = ie->value.choice.TransactionID;
        break;
      case F1AP_ProtocolIE_ID_id_LMF_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementRequestIEs__value_PR_LMF_MeasurementID);
        out->lmf_measurement_id = ie->value.choice.LMF_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_RAN_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementRequestIEs__value_PR_RAN_MeasurementID);
        out->ran_measurement_id = ie->value.choice.RAN_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_TRP_MeasurementRequestList:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementRequestIEs__value_PR_TRP_MeasurementRequestList);
        uint32_t trp_meas_req_list_len = ie->value.choice.TRP_MeasurementRequestList.list.count;
        AssertError(trp_meas_req_list_len > 0, return false, "at least 1 TRP must be present");
        out->trp_measurement_request_list.trp_measurement_request_list_length = trp_meas_req_list_len;
        out->trp_measurement_request_list.trp_measurement_request_item =
            calloc_or_fail(trp_meas_req_list_len, sizeof(*out->trp_measurement_request_list.trp_measurement_request_item));
        for (int i = 0; i < trp_meas_req_list_len; i++) {
          out->trp_measurement_request_list.trp_measurement_request_item[i].tRPID =
              ie->value.choice.TRP_MeasurementRequestList.list.array[i]->tRPID;
        }
        break;
      case F1AP_ProtocolIE_ID_id_PosReportCharacteristics:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementRequestIEs__value_PR_PosReportCharacteristics);
        out->pos_report_characteristics = ie->value.choice.PosReportCharacteristics;
        break;
      case F1AP_ProtocolIE_ID_id_PosMeasurementPeriodicity:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementRequestIEs__value_PR_MeasurementPeriodicity);
        out->measurement_periodicity = ie->value.choice.MeasurementPeriodicity;
        break;
      case F1AP_ProtocolIE_ID_id_PosMeasurementQuantities:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementRequestIEs__value_PR_PosMeasurementQuantities);

        uint32_t pos_meas_quantities_len = ie->value.choice.PosMeasurementQuantities.list.count;
        AssertError(pos_meas_quantities_len > 0, return false, "at least 1 position measurement must be present");
        out->pos_measurement_quantities.pos_measurement_quantities_length = pos_meas_quantities_len;
        out->pos_measurement_quantities.pos_measurement_quantities_item =
            calloc_or_fail(pos_meas_quantities_len, sizeof(*out->pos_measurement_quantities.pos_measurement_quantities_item));
        for (int i = 0; i < pos_meas_quantities_len; i++) {
          f1ap_pos_measurement_quantities_item_t *pos_meas_quantities_item =
              &out->pos_measurement_quantities.pos_measurement_quantities_item[i];
          F1AP_PosMeasurementQuantities_Item_t *f1_PosMeasurementQuantities_Item =
              ie->value.choice.PosMeasurementQuantities.list.array[i];
          pos_meas_quantities_item->posMeasurementType = f1_PosMeasurementQuantities_Item->posMeasurementType;
        }
        break;
      case F1AP_ProtocolIE_ID_id_SFNInitialisationTime:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not supported, skipping\n", ie->id);
        break;
      case F1AP_ProtocolIE_ID_id_SRSConfiguration:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementRequestIEs__value_PR_SRSConfiguration);
        out->srs_configuration = calloc_or_fail(1, sizeof(*out->srs_configuration));
        uint32_t srs_carrier_list_len = ie->value.choice.SRSConfiguration.sRSCarrier_List.list.count;
        AssertError(srs_carrier_list_len > 0, return false, "at least 1 SRS carrier list must be present");
        out->srs_configuration->srs_carrier_list.srs_carrier_list_length = srs_carrier_list_len;
        out->srs_configuration->srs_carrier_list.srs_carrier_list_item =
            calloc_or_fail(srs_carrier_list_len, sizeof(*out->srs_configuration->srs_carrier_list.srs_carrier_list_item));
        for (int i = 0; i < srs_carrier_list_len; i++) {
          F1AP_SRSCarrier_List_Item_t *f1_srs_carrier_list_item = ie->value.choice.SRSConfiguration.sRSCarrier_List.list.array[i];
          f1ap_srs_carrier_list_item_t *srs_carrier_list_item = &out->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
          decode_srs_carrier_list(f1_srs_carrier_list_item, srs_carrier_list_item);
        }
        break;
      case F1AP_ProtocolIE_ID_id_MeasurementBeamInfoRequest:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not supported, skipping\n", ie->id);
        break;
      case F1AP_ProtocolIE_ID_id_SystemFrameNumber:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not supported, skipping\n", ie->id);
        break;
      case F1AP_ProtocolIE_ID_id_SlotNumber:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not supported, skipping\n", ie->id);
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 Positioning Measurement request deep copy
 */
f1ap_positioning_measurement_req_t cp_positioning_measurement_req(const f1ap_positioning_measurement_req_t *orig)
{
  // copy all mandatory fields that are not dynamic memory
  f1ap_positioning_measurement_req_t cp = {
      .transaction_id = orig->transaction_id,
      .lmf_measurement_id = orig->lmf_measurement_id,
      .ran_measurement_id = orig->ran_measurement_id,
  };

  uint32_t trp_meas_req_list_len = orig->trp_measurement_request_list.trp_measurement_request_list_length;
  AssertFatal(trp_meas_req_list_len > 0, "at least 1 TRP must be present");
  cp.trp_measurement_request_list.trp_measurement_request_list_length = trp_meas_req_list_len;
  cp.trp_measurement_request_list.trp_measurement_request_item =
      calloc_or_fail(trp_meas_req_list_len, sizeof(*cp.trp_measurement_request_list.trp_measurement_request_item));
  for (int i = 0; i < trp_meas_req_list_len; i++) {
    cp.trp_measurement_request_list.trp_measurement_request_item[i].tRPID =
        orig->trp_measurement_request_list.trp_measurement_request_item[i].tRPID;
  }

  cp.pos_report_characteristics = orig->pos_report_characteristics;
  if (orig->pos_report_characteristics == F1AP_POSREPORTCHARACTERISTICS_PERIODIC) {
    cp.measurement_periodicity = orig->measurement_periodicity;
  }

  uint32_t pos_meas_quantities_len = orig->pos_measurement_quantities.pos_measurement_quantities_length;
  AssertFatal(pos_meas_quantities_len > 0, "at least 1 position measurement must be present");
  cp.pos_measurement_quantities.pos_measurement_quantities_length = pos_meas_quantities_len;
  cp.pos_measurement_quantities.pos_measurement_quantities_item =
      calloc_or_fail(pos_meas_quantities_len, sizeof(*cp.pos_measurement_quantities.pos_measurement_quantities_item));
  for (int i = 0; i < pos_meas_quantities_len; i++) {
    f1ap_pos_measurement_quantities_item_t *pos_meas_quantities_item =
        &orig->pos_measurement_quantities.pos_measurement_quantities_item[i];
    f1ap_pos_measurement_quantities_item_t *cp_pos_meas_quantities_item =
        &cp.pos_measurement_quantities.pos_measurement_quantities_item[i];
    cp_pos_meas_quantities_item->posMeasurementType = pos_meas_quantities_item->posMeasurementType;
  }

  /* optional: SRS Configuration */
  if (orig->srs_configuration) {
    cp.srs_configuration = calloc_or_fail(1, sizeof(*cp.srs_configuration));
    uint32_t srs_carrier_list_len = orig->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    cp.srs_configuration->srs_carrier_list.srs_carrier_list_length = srs_carrier_list_len;
    cp.srs_configuration->srs_carrier_list.srs_carrier_list_item =
        calloc_or_fail(srs_carrier_list_len, sizeof(*cp.srs_configuration->srs_carrier_list.srs_carrier_list_item));
    for (int i = 0; i < srs_carrier_list_len; i++) {
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_orig =
          &orig->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_cp = &cp.srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      cp_srs_carrier_list(srs_carrier_list_item_cp, srs_carrier_list_item_orig);
    }
  }

  return cp;
}

/**
 * @brief F1 Positioning Measurement request equality check
 */
bool eq_positioning_measurement_req(const f1ap_positioning_measurement_req_t *a, const f1ap_positioning_measurement_req_t *b)
{
  _F1_EQ_CHECK_INT(a->transaction_id, b->transaction_id);
  _F1_EQ_CHECK_INT(a->lmf_measurement_id, b->lmf_measurement_id);
  _F1_EQ_CHECK_INT(a->ran_measurement_id, b->ran_measurement_id);

  uint32_t trp_meas_req_list_len = a->trp_measurement_request_list.trp_measurement_request_list_length;
  AssertFatal(trp_meas_req_list_len > 0, "at least 1 TRP must be present");
  _F1_EQ_CHECK_INT(b->trp_measurement_request_list.trp_measurement_request_list_length, trp_meas_req_list_len);
  for (int i = 0; i < trp_meas_req_list_len; i++) {
    _F1_EQ_CHECK_INT(a->trp_measurement_request_list.trp_measurement_request_item[i].tRPID,
                     b->trp_measurement_request_list.trp_measurement_request_item[i].tRPID);
  }

  _F1_EQ_CHECK_INT(a->pos_report_characteristics, b->pos_report_characteristics);
  if (a->pos_report_characteristics == F1AP_POSREPORTCHARACTERISTICS_PERIODIC) {
    _F1_EQ_CHECK_INT(a->measurement_periodicity, b->measurement_periodicity);
  }

  uint32_t pos_meas_quantities_len = a->pos_measurement_quantities.pos_measurement_quantities_length;
  AssertFatal(pos_meas_quantities_len > 0, "at least 1 position measurement must be present");
  _F1_EQ_CHECK_INT(b->pos_measurement_quantities.pos_measurement_quantities_length, pos_meas_quantities_len);
  for (int i = 0; i < pos_meas_quantities_len; i++) {
    f1ap_pos_measurement_quantities_item_t *a_pos_meas_quantities_item =
        &a->pos_measurement_quantities.pos_measurement_quantities_item[i];
    f1ap_pos_measurement_quantities_item_t *b_pos_meas_quantities_item =
        &b->pos_measurement_quantities.pos_measurement_quantities_item[i];
    _F1_EQ_CHECK_INT(a_pos_meas_quantities_item->posMeasurementType, b_pos_meas_quantities_item->posMeasurementType);
  }

  /* optional: SRS Configuration */
  if ((a->srs_configuration == NULL) != (b->srs_configuration == NULL)) {
    return false;
  }
  if (a->srs_configuration) {
    uint32_t srs_carrier_list_len = a->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    _F1_EQ_CHECK_INT(b->srs_configuration->srs_carrier_list.srs_carrier_list_length, srs_carrier_list_len);
    for (int i = 0; i < srs_carrier_list_len; i++) {
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_a = &a->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_b = &b->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      _F1_CHECK_EXP(eq_srs_carrier_list(srs_carrier_list_item_a, srs_carrier_list_item_b));
    }
  }

  return true;
}

/**
 * @brief Free Allocated F1 Positioning Measurement request
 */
void free_positioning_measurement_req(f1ap_positioning_measurement_req_t *msg)
{
  free(msg->trp_measurement_request_list.trp_measurement_request_item);
  free(msg->pos_measurement_quantities.pos_measurement_quantities_item);

  if (msg->srs_configuration) {
    uint32_t srs_carrier_list_len = msg->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    for (int i = 0; i < srs_carrier_list_len; i++) {
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item = &msg->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      free(srs_carrier_list_item->uplink_channel_bw_per_scs_list.scs_specific_carrier);

      f1ap_active_ul_bwp_t *active_ul_bwp = &srs_carrier_list_item->active_ul_bwp;
      f1ap_srs_config_t *sRSConfig = &active_ul_bwp->sRSConfig;
      if (sRSConfig->sRSResource_List) {
        f1ap_srs_resource_list_t *srs_resource_list = sRSConfig->sRSResource_List;
        free(srs_resource_list->srs_resource);
        free(sRSConfig->sRSResource_List);
      }
      if (sRSConfig->posSRSResource_List) {
        f1ap_pos_srs_resource_list_t *pos_srs_resource_list = sRSConfig->posSRSResource_List;
        free(pos_srs_resource_list->pos_srs_resource_item);
        free(sRSConfig->posSRSResource_List);
      }
      if (sRSConfig->sRSResourceSet_List) {
        f1ap_srs_resource_set_list_t *srs_resource_set_list = sRSConfig->sRSResourceSet_List;
        uint32_t srs_resource_set_list_length = srs_resource_set_list->srs_resource_set_list_length;
        for (int j = 0; j < srs_resource_set_list_length; j++) {
          f1ap_srs_resource_set_t *srs_resource_set = &srs_resource_set_list->srs_resource_set[j];
          free(srs_resource_set->sRSResourceID_List.srs_resource_id);
        }
        free(srs_resource_set_list->srs_resource_set);
        free(sRSConfig->sRSResourceSet_List);
      }
      if (sRSConfig->posSRSResourceSet_List) {
        f1ap_pos_srs_resource_set_list_t *pos_srs_resource_set_list = sRSConfig->posSRSResourceSet_List;
        uint32_t pos_srs_resource_set_list_length = pos_srs_resource_set_list->pos_srs_resource_set_list_length;
        for (int j = 0; j < pos_srs_resource_set_list_length; j++) {
          f1ap_pos_srs_resource_set_item_t *pos_srs_resource_set = &pos_srs_resource_set_list->pos_srs_resource_set_item[j];
          free(pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id);
        }
        free(pos_srs_resource_set_list->pos_srs_resource_set_item);
        free(sRSConfig->posSRSResourceSet_List);
      }
    }
    free(msg->srs_configuration->srs_carrier_list.srs_carrier_list_item);
    free(msg->srs_configuration);
  }
}

/**
 * @brief Encode F1 positioning measurement response to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_measurement_resp(const f1ap_positioning_measurement_resp_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_successfulOutcome;
  asn1cCalloc(pdu->choice.successfulOutcome, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningMeasurementExchange;
  tmp->criticality = F1AP_Criticality_reject;
  tmp->value.present = F1AP_SuccessfulOutcome__value_PR_PositioningMeasurementResponse;
  F1AP_PositioningMeasurementResponse_t *out = &tmp->value.choice.PositioningMeasurementResponse;

  /* mandatory : TransactionID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementResponseIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_TransactionID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningMeasurementResponseIEs__value_PR_TransactionID;
  ie1->value.choice.TransactionID = msg->transaction_id;

  /* mandatory : LMF_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementResponseIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_LMF_MeasurementID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningMeasurementResponseIEs__value_PR_LMF_MeasurementID;
  ie2->value.choice.LMF_MeasurementID = msg->lmf_measurement_id;

  /* mandatory : RAN_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementResponseIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_RAN_MeasurementID;
  ie3->criticality = F1AP_Criticality_reject;
  ie3->value.present = F1AP_PositioningMeasurementResponseIEs__value_PR_RAN_MeasurementID;
  ie3->value.choice.RAN_MeasurementID = msg->ran_measurement_id;

  /* Positioning Measurement Result List */
  if (msg->pos_measurement_result_list) {
    asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementResponseIEs_t, ie4);
    ie4->id = F1AP_ProtocolIE_ID_id_PosMeasurementResultList;
    ie4->criticality = F1AP_Criticality_reject;
    ie4->value.present = F1AP_PositioningMeasurementResponseIEs__value_PR_PosMeasurementResultList;
    for (int i = 0; i < msg->pos_measurement_result_list->pos_measurement_result_list_length; i++) {
      // mandatory : Positioning Measurement Result List Item
      asn1cSequenceAdd(ie4->value.choice.PosMeasurementResultList.list,
                       F1AP_PosMeasurementResultList_Item_t,
                       f1_pos_meas_result_list_item);
      encode_positioning_measurement_result(
          &f1_pos_meas_result_list_item->posMeasurementResult,
          &msg->pos_measurement_result_list->pos_measurement_result_list_item[i].posMeasurementResult);
      f1_pos_meas_result_list_item->tRPID = msg->pos_measurement_result_list->pos_measurement_result_list_item[i].tRPID;
    }
  }

  return pdu;
}

/**
 * @brief Decode F1 Positioning Measurement response
 */
bool decode_positioning_measurement_resp(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_measurement_resp_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningMeasurementResponse_t *in = &pdu->choice.successfulOutcome->value.choice.PositioningMeasurementResponse;
  F1AP_PositioningMeasurementResponseIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementResponseIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_TransactionID, true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementResponseIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_LMF_MeasurementID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementResponseIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_RAN_MeasurementID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementResponseIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_PosMeasurementResultList,
                   false);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_TransactionID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementResponseIEs__value_PR_TransactionID);
        out->transaction_id = ie->value.choice.TransactionID;
        break;
      case F1AP_ProtocolIE_ID_id_LMF_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementResponseIEs__value_PR_LMF_MeasurementID);
        out->lmf_measurement_id = ie->value.choice.LMF_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_RAN_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementResponseIEs__value_PR_RAN_MeasurementID);
        out->ran_measurement_id = ie->value.choice.RAN_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_PosMeasurementResultList:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementResponseIEs__value_PR_PosMeasurementResultList);
        uint32_t pos_meas_result_list_len = ie->value.choice.PosMeasurementResultList.list.count;
        out->pos_measurement_result_list = calloc_or_fail(1, sizeof(*out->pos_measurement_result_list));
        out->pos_measurement_result_list->pos_measurement_result_list_length = pos_meas_result_list_len;
        out->pos_measurement_result_list->pos_measurement_result_list_item =
            calloc_or_fail(pos_meas_result_list_len, sizeof(*out->pos_measurement_result_list->pos_measurement_result_list_item));
        for (int i = 0; i < pos_meas_result_list_len; i++) {
          F1AP_PosMeasurementResultList_Item_t *f1_pos_meas_result_list_item =
              ie->value.choice.PosMeasurementResultList.list.array[i];
          f1ap_pos_measurement_result_list_item_t *pos_meas_result_list_item =
              &out->pos_measurement_result_list->pos_measurement_result_list_item[i];
          _F1_CHECK_EXP(decode_positioning_measurement_result(&f1_pos_meas_result_list_item->posMeasurementResult,
                                                              &pos_meas_result_list_item->posMeasurementResult));
          pos_meas_result_list_item->tRPID = f1_pos_meas_result_list_item->tRPID;
        }
        break;
      case F1AP_ProtocolIE_ID_id_CriticalityDiagnostics:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 Positioning Measurement response deep copy
 */
f1ap_positioning_measurement_resp_t cp_positioning_measurement_resp(const f1ap_positioning_measurement_resp_t *orig)
{
  // copy all mandatory fields that are not dynamic memory
  f1ap_positioning_measurement_resp_t cp = {
      .transaction_id = orig->transaction_id,
      .lmf_measurement_id = orig->lmf_measurement_id,
      .ran_measurement_id = orig->ran_measurement_id,
  };

  if (orig->pos_measurement_result_list) {
    cp.pos_measurement_result_list = calloc_or_fail(1, sizeof(*cp.pos_measurement_result_list));
    uint32_t pos_meas_result_list_len = orig->pos_measurement_result_list->pos_measurement_result_list_length;
    cp.pos_measurement_result_list->pos_measurement_result_list_length = pos_meas_result_list_len;
    cp.pos_measurement_result_list->pos_measurement_result_list_item =
        calloc_or_fail(pos_meas_result_list_len, sizeof(*cp.pos_measurement_result_list->pos_measurement_result_list_item));
    for (int i = 0; i < pos_meas_result_list_len; i++) {
      f1ap_pos_measurement_result_list_item_t *cp_pos_meas_result_list_item =
          &cp.pos_measurement_result_list->pos_measurement_result_list_item[i];
      f1ap_pos_measurement_result_list_item_t *pos_meas_result_list_item =
          &orig->pos_measurement_result_list->pos_measurement_result_list_item[i];
      cp_positioning_measurement_result(&pos_meas_result_list_item->posMeasurementResult,
                                        &cp_pos_meas_result_list_item->posMeasurementResult);
      cp_pos_meas_result_list_item->tRPID = pos_meas_result_list_item->tRPID;
    }
  }

  return cp;
}

/**
 * @brief F1 Positioning Measurement response equality check
 */
bool eq_positioning_measurement_resp(const f1ap_positioning_measurement_resp_t *a, const f1ap_positioning_measurement_resp_t *b)
{
  _F1_EQ_CHECK_INT(a->transaction_id, b->transaction_id);
  _F1_EQ_CHECK_INT(a->lmf_measurement_id, b->lmf_measurement_id);
  _F1_EQ_CHECK_INT(a->ran_measurement_id, b->ran_measurement_id);

  if ((a->pos_measurement_result_list == NULL) != (b->pos_measurement_result_list == NULL)) {
    return false;
  }
  if (a->pos_measurement_result_list) {
    uint32_t pos_meas_result_list_len = a->pos_measurement_result_list->pos_measurement_result_list_length;
    _F1_EQ_CHECK_INT(b->pos_measurement_result_list->pos_measurement_result_list_length, pos_meas_result_list_len);
    for (int i = 0; i < pos_meas_result_list_len; i++) {
      f1ap_pos_measurement_result_list_item_t *pos_meas_result_list_item_a =
          &a->pos_measurement_result_list->pos_measurement_result_list_item[i];
      f1ap_pos_measurement_result_list_item_t *pos_meas_result_list_item_b =
          &b->pos_measurement_result_list->pos_measurement_result_list_item[i];
      _F1_CHECK_EXP(eq_positioning_measurement_result(&pos_meas_result_list_item_a->posMeasurementResult,
                                                      &pos_meas_result_list_item_b->posMeasurementResult));
      _F1_EQ_CHECK_INT(pos_meas_result_list_item_a->tRPID, pos_meas_result_list_item_b->tRPID);
    }
  }

  return true;
}

/**
 * @brief Free Allocated F1 Positioning Measurement response
 */
void free_positioning_measurement_resp(f1ap_positioning_measurement_resp_t *msg)
{
  if (msg->pos_measurement_result_list) {
    uint32_t pos_meas_result_list_len = msg->pos_measurement_result_list->pos_measurement_result_list_length;
    for (int i = 0; i < pos_meas_result_list_len; i++) {
      f1ap_pos_measurement_result_t *posMeasurementResult =
          &msg->pos_measurement_result_list->pos_measurement_result_list_item[i].posMeasurementResult;
      uint32_t pos_meas_result_length = posMeasurementResult->f1ap_pos_measurement_result_length;
      for (int j = 0; j < pos_meas_result_length; j++) {
        f1ap_pos_measurement_result_item_t *pos_measurement_result_item = &posMeasurementResult->pos_measurement_result_item[j];
        f1ap_measured_results_value_t *measuredResultsValue = &pos_measurement_result_item->measuredResultsValue;
        if (measuredResultsValue->present == F1AP_MEASURED_RESULTS_VALUE_PR_UL_ANGLEOFARRIVAL) {
          if (measuredResultsValue->choice.uL_AngleOfArrival.zenithAoA) {
            free(measuredResultsValue->choice.uL_AngleOfArrival.zenithAoA);
          }
          if (measuredResultsValue->choice.uL_AngleOfArrival.lCS_to_GCS_TranslationAoA) {
            free(measuredResultsValue->choice.uL_AngleOfArrival.lCS_to_GCS_TranslationAoA);
          }
        }
      }
      free(posMeasurementResult->pos_measurement_result_item);
    }
    free(msg->pos_measurement_result_list->pos_measurement_result_list_item);
    free(msg->pos_measurement_result_list);
  }
}

/**
 * @brief Encode F1 positioning measurement failure to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_measurement_failure(const f1ap_positioning_measurement_failure_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_unsuccessfulOutcome;
  asn1cCalloc(pdu->choice.unsuccessfulOutcome, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningMeasurementExchange;
  tmp->criticality = F1AP_Criticality_reject;
  tmp->value.present = F1AP_UnsuccessfulOutcome__value_PR_PositioningMeasurementFailure;
  F1AP_PositioningMeasurementFailure_t *out = &tmp->value.choice.PositioningMeasurementFailure;

  /* mandatory : TransactionID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementFailureIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_TransactionID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningMeasurementFailureIEs__value_PR_TransactionID;
  ie1->value.choice.TransactionID = msg->transaction_id;

  /* mandatory : LMF_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementFailureIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_LMF_MeasurementID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningMeasurementFailureIEs__value_PR_LMF_MeasurementID;
  ie2->value.choice.LMF_MeasurementID = msg->lmf_measurement_id;

  /* mandatory : RAN_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementFailureIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_RAN_MeasurementID;
  ie3->criticality = F1AP_Criticality_reject;
  ie3->value.present = F1AP_PositioningMeasurementFailureIEs__value_PR_RAN_MeasurementID;
  ie3->value.choice.RAN_MeasurementID = msg->ran_measurement_id;

  /* mandatory : Cause */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementFailureIEs_t, ie4);
  ie4->id = F1AP_ProtocolIE_ID_id_Cause;
  ie4->criticality = F1AP_Criticality_ignore;
  ie4->value.present = F1AP_PositioningMeasurementFailureIEs__value_PR_Cause;
  ie4->value.choice.Cause = encode_f1ap_cause(msg->cause, msg->cause_value);

  return pdu;
}

/**
 * @brief Decode F1 positioning measurement failure
 */
bool decode_positioning_measurement_failure(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_measurement_failure_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningMeasurementFailure_t *in = &pdu->choice.unsuccessfulOutcome->value.choice.PositioningMeasurementFailure;
  F1AP_PositioningMeasurementFailureIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementFailureIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_TransactionID, true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementFailureIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_LMF_MeasurementID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementFailureIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_RAN_MeasurementID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementFailureIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_Cause, true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_TransactionID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementFailureIEs__value_PR_TransactionID);
        out->transaction_id = ie->value.choice.TransactionID;
        break;
      case F1AP_ProtocolIE_ID_id_LMF_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementFailureIEs__value_PR_LMF_MeasurementID);
        out->lmf_measurement_id = ie->value.choice.LMF_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_RAN_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementFailureIEs__value_PR_RAN_MeasurementID);
        out->ran_measurement_id = ie->value.choice.RAN_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_Cause:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementFailureIEs__value_PR_Cause);
        _F1_CHECK_EXP(decode_f1ap_cause(ie->value.choice.Cause, &out->cause, &out->cause_value));
        break;
      case F1AP_ProtocolIE_ID_id_CriticalityDiagnostics:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld not handled, skipping\n", ie->id);
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 positioning measurement failure deep copy
 */
f1ap_positioning_measurement_failure_t cp_positioning_measurement_failure(const f1ap_positioning_measurement_failure_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_positioning_measurement_failure_t cp = {
      .transaction_id = orig->transaction_id,
      .lmf_measurement_id = orig->lmf_measurement_id,
      .ran_measurement_id = orig->ran_measurement_id,
      .cause = orig->cause,
      .cause_value = orig->cause_value,
  };

  return cp;
}

/**
 * @brief F1 positioning measurement failure equality check
 */
bool eq_positioning_measurement_failure(const f1ap_positioning_measurement_failure_t *a,
                                        const f1ap_positioning_measurement_failure_t *b)
{
  _F1_EQ_CHECK_INT(a->transaction_id, b->transaction_id);
  _F1_EQ_CHECK_INT(a->lmf_measurement_id, b->lmf_measurement_id);
  _F1_EQ_CHECK_INT(a->ran_measurement_id, b->ran_measurement_id);
  _F1_EQ_CHECK_INT(a->cause, b->cause);
  _F1_EQ_CHECK_LONG(a->cause_value, b->cause_value);

  return true;
}

/**
 * @brief Free Allocated F1 positioning measurement failure
 */
void free_positioning_measurement_failure(f1ap_positioning_measurement_failure_t *msg)
{
  // nothing to free
}

/**
 * @brief Encode F1 positioning measurement report to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_measurement_report(const f1ap_positioning_measurement_report_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_initiatingMessage;
  asn1cCalloc(pdu->choice.initiatingMessage, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningMeasurementReport;
  tmp->criticality = F1AP_Criticality_ignore;
  tmp->value.present = F1AP_InitiatingMessage__value_PR_PositioningMeasurementReport;
  F1AP_PositioningMeasurementReport_t *out = &tmp->value.choice.PositioningMeasurementReport;

  /* mandatory : TransactionID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementReportIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_TransactionID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningMeasurementReportIEs__value_PR_TransactionID;
  ie1->value.choice.TransactionID = msg->transaction_id;

  /* mandatory : LMF_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementReportIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_LMF_MeasurementID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningMeasurementReportIEs__value_PR_LMF_MeasurementID;
  ie2->value.choice.LMF_MeasurementID = msg->lmf_measurement_id;

  /* mandatory : RAN_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementReportIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_RAN_MeasurementID;
  ie3->criticality = F1AP_Criticality_reject;
  ie3->value.present = F1AP_PositioningMeasurementReportIEs__value_PR_RAN_MeasurementID;
  ie3->value.choice.RAN_MeasurementID = msg->ran_measurement_id;

  /* Positioning Measurement Result List */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementReportIEs_t, ie4);
  ie4->id = F1AP_ProtocolIE_ID_id_PosMeasurementResultList;
  ie4->criticality = F1AP_Criticality_reject;
  ie4->value.present = F1AP_PositioningMeasurementReportIEs__value_PR_PosMeasurementResultList;
  for (int i = 0; i < msg->pos_measurement_result_list->pos_measurement_result_list_length; i++) {
    // mandatory : Positioning Measurement Result List Item (M)
    asn1cSequenceAdd(ie4->value.choice.PosMeasurementResultList.list,
                     F1AP_PosMeasurementResultList_Item_t,
                     f1_pos_meas_result_list_item);
    encode_positioning_measurement_result(
        &f1_pos_meas_result_list_item->posMeasurementResult,
        &msg->pos_measurement_result_list->pos_measurement_result_list_item[i].posMeasurementResult);
    f1_pos_meas_result_list_item->tRPID = msg->pos_measurement_result_list->pos_measurement_result_list_item[i].tRPID;
  }

  return pdu;
}

/**
 * @brief Decode F1 Positioning Measurement report
 */
bool decode_positioning_measurement_report(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_measurement_report_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningMeasurementReport_t *in = &pdu->choice.initiatingMessage->value.choice.PositioningMeasurementReport;
  F1AP_PositioningMeasurementReportIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementReportIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_TransactionID, true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementReportIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_LMF_MeasurementID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementReportIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_RAN_MeasurementID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementReportIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_PosMeasurementResultList,
                   true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_TransactionID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementReportIEs__value_PR_TransactionID);
        out->transaction_id = ie->value.choice.TransactionID;
        break;
      case F1AP_ProtocolIE_ID_id_LMF_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementReportIEs__value_PR_LMF_MeasurementID);
        out->lmf_measurement_id = ie->value.choice.LMF_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_RAN_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementReportIEs__value_PR_RAN_MeasurementID);
        out->ran_measurement_id = ie->value.choice.RAN_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_PosMeasurementResultList:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementReportIEs__value_PR_PosMeasurementResultList);
        uint32_t pos_meas_result_list_len = ie->value.choice.PosMeasurementResultList.list.count;
        out->pos_measurement_result_list = calloc_or_fail(1, sizeof(*out->pos_measurement_result_list));
        out->pos_measurement_result_list->pos_measurement_result_list_length = pos_meas_result_list_len;
        out->pos_measurement_result_list->pos_measurement_result_list_item =
            calloc_or_fail(pos_meas_result_list_len, sizeof(*out->pos_measurement_result_list->pos_measurement_result_list_item));
        for (int i = 0; i < pos_meas_result_list_len; i++) {
          F1AP_PosMeasurementResultList_Item_t *f1_pos_meas_result_list_item =
              ie->value.choice.PosMeasurementResultList.list.array[i];
          f1ap_pos_measurement_result_list_item_t *pos_meas_result_list_item =
              &out->pos_measurement_result_list->pos_measurement_result_list_item[i];
          _F1_CHECK_EXP(decode_positioning_measurement_result(&f1_pos_meas_result_list_item->posMeasurementResult,
                                                              &pos_meas_result_list_item->posMeasurementResult));
          pos_meas_result_list_item->tRPID = f1_pos_meas_result_list_item->tRPID;
        }
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 Positioning Measurement report deep copy
 */
f1ap_positioning_measurement_report_t cp_positioning_measurement_report(const f1ap_positioning_measurement_report_t *orig)
{
  // copy all mandatory fields that are not dynamic memory
  f1ap_positioning_measurement_report_t cp = {
      .transaction_id = orig->transaction_id,
      .lmf_measurement_id = orig->lmf_measurement_id,
      .ran_measurement_id = orig->ran_measurement_id,
  };

  cp.pos_measurement_result_list = calloc_or_fail(1, sizeof(*cp.pos_measurement_result_list));
  uint32_t pos_meas_result_list_len = orig->pos_measurement_result_list->pos_measurement_result_list_length;
  cp.pos_measurement_result_list->pos_measurement_result_list_length = pos_meas_result_list_len;
  cp.pos_measurement_result_list->pos_measurement_result_list_item =
      calloc_or_fail(pos_meas_result_list_len, sizeof(*cp.pos_measurement_result_list->pos_measurement_result_list_item));
  for (int i = 0; i < pos_meas_result_list_len; i++) {
    f1ap_pos_measurement_result_list_item_t *cp_pos_meas_result_list_item =
        &cp.pos_measurement_result_list->pos_measurement_result_list_item[i];
    f1ap_pos_measurement_result_list_item_t *pos_meas_result_list_item =
        &orig->pos_measurement_result_list->pos_measurement_result_list_item[i];
    cp_positioning_measurement_result(&pos_meas_result_list_item->posMeasurementResult,
                                      &cp_pos_meas_result_list_item->posMeasurementResult);
    cp_pos_meas_result_list_item->tRPID = pos_meas_result_list_item->tRPID;
  }

  return cp;
}

/**
 * @brief F1 Positioning Measurement report equality check
 */
bool eq_positioning_measurement_report(const f1ap_positioning_measurement_report_t *a,
                                       const f1ap_positioning_measurement_report_t *b)
{
  _F1_EQ_CHECK_INT(a->transaction_id, b->transaction_id);
  _F1_EQ_CHECK_INT(a->lmf_measurement_id, b->lmf_measurement_id);
  _F1_EQ_CHECK_INT(a->ran_measurement_id, b->ran_measurement_id);

  uint32_t pos_meas_result_list_len = a->pos_measurement_result_list->pos_measurement_result_list_length;
  _F1_EQ_CHECK_INT(b->pos_measurement_result_list->pos_measurement_result_list_length, pos_meas_result_list_len);
  for (int i = 0; i < pos_meas_result_list_len; i++) {
    f1ap_pos_measurement_result_list_item_t *pos_meas_result_list_item_a =
        &a->pos_measurement_result_list->pos_measurement_result_list_item[i];
    f1ap_pos_measurement_result_list_item_t *pos_meas_result_list_item_b =
        &b->pos_measurement_result_list->pos_measurement_result_list_item[i];
    _F1_CHECK_EXP(eq_positioning_measurement_result(&pos_meas_result_list_item_a->posMeasurementResult,
                                                    &pos_meas_result_list_item_b->posMeasurementResult));
    _F1_EQ_CHECK_INT(pos_meas_result_list_item_a->tRPID, pos_meas_result_list_item_b->tRPID);
  }

  return true;
}

/**
 * @brief Free Allocated F1 Positioning Measurement report
 */
void free_positioning_measurement_report(f1ap_positioning_measurement_report_t *msg)
{
  uint32_t pos_meas_result_list_len = msg->pos_measurement_result_list->pos_measurement_result_list_length;
  for (int i = 0; i < pos_meas_result_list_len; i++) {
    f1ap_pos_measurement_result_t *posMeasurementResult =
        &msg->pos_measurement_result_list->pos_measurement_result_list_item[i].posMeasurementResult;
    uint32_t pos_meas_result_length = posMeasurementResult->f1ap_pos_measurement_result_length;
    for (int j = 0; j < pos_meas_result_length; j++) {
      f1ap_pos_measurement_result_item_t *pos_measurement_result_item = &posMeasurementResult->pos_measurement_result_item[j];
      f1ap_measured_results_value_t *measuredResultsValue = &pos_measurement_result_item->measuredResultsValue;
      if (measuredResultsValue->present == F1AP_MEASURED_RESULTS_VALUE_PR_UL_ANGLEOFARRIVAL) {
        if (measuredResultsValue->choice.uL_AngleOfArrival.zenithAoA) {
          free(measuredResultsValue->choice.uL_AngleOfArrival.zenithAoA);
        }
        if (measuredResultsValue->choice.uL_AngleOfArrival.lCS_to_GCS_TranslationAoA) {
          free(measuredResultsValue->choice.uL_AngleOfArrival.lCS_to_GCS_TranslationAoA);
        }
      }
    }
    free(posMeasurementResult->pos_measurement_result_item);
  }
  free(msg->pos_measurement_result_list->pos_measurement_result_list_item);
  free(msg->pos_measurement_result_list);
}

/**
 * @brief Encode F1 positioning measurement abort to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_measurement_abort(const f1ap_positioning_measurement_abort_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_initiatingMessage;
  asn1cCalloc(pdu->choice.initiatingMessage, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningMeasurementAbort;
  tmp->criticality = F1AP_Criticality_ignore;
  tmp->value.present = F1AP_InitiatingMessage__value_PR_PositioningMeasurementAbort;
  F1AP_PositioningMeasurementAbort_t *out = &tmp->value.choice.PositioningMeasurementAbort;

  /* mandatory : TransactionID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementAbortIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_TransactionID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningMeasurementAbortIEs__value_PR_TransactionID;
  ie1->value.choice.TransactionID = msg->transaction_id;

  /* mandatory : LMF_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementAbortIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_LMF_MeasurementID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningMeasurementAbortIEs__value_PR_LMF_MeasurementID;
  ie2->value.choice.LMF_MeasurementID = msg->lmf_measurement_id;

  /* mandatory : RAN_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementAbortIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_RAN_MeasurementID;
  ie3->criticality = F1AP_Criticality_reject;
  ie3->value.present = F1AP_PositioningMeasurementAbortIEs__value_PR_RAN_MeasurementID;
  ie3->value.choice.RAN_MeasurementID = msg->ran_measurement_id;

  return pdu;
}

/**
 * @brief Decode F1 positioning measurement abort
 */
bool decode_positioning_measurement_abort(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_measurement_abort_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningMeasurementAbort_t *in = &pdu->choice.initiatingMessage->value.choice.PositioningMeasurementAbort;
  F1AP_PositioningMeasurementAbortIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementAbortIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_TransactionID, true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementAbortIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_LMF_MeasurementID, true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementAbortIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_RAN_MeasurementID, true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_TransactionID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementAbortIEs__value_PR_TransactionID);
        out->transaction_id = ie->value.choice.TransactionID;
        break;
      case F1AP_ProtocolIE_ID_id_LMF_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementAbortIEs__value_PR_LMF_MeasurementID);
        out->lmf_measurement_id = ie->value.choice.LMF_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_RAN_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementAbortIEs__value_PR_RAN_MeasurementID);
        out->ran_measurement_id = ie->value.choice.RAN_MeasurementID;
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 positioning measurement abort deep copy
 */
f1ap_positioning_measurement_abort_t cp_positioning_measurement_abort(const f1ap_positioning_measurement_abort_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_positioning_measurement_abort_t cp = {
      .transaction_id = orig->transaction_id,
      .lmf_measurement_id = orig->lmf_measurement_id,
      .ran_measurement_id = orig->ran_measurement_id,
  };

  return cp;
}

/**
 * @brief F1 positioning measurement abort equality check
 */
bool eq_positioning_measurement_abort(const f1ap_positioning_measurement_abort_t *a, const f1ap_positioning_measurement_abort_t *b)
{
  _F1_EQ_CHECK_INT(a->transaction_id, b->transaction_id);
  _F1_EQ_CHECK_INT(a->lmf_measurement_id, b->lmf_measurement_id);
  _F1_EQ_CHECK_INT(a->ran_measurement_id, b->ran_measurement_id);

  return true;
}

/**
 * @brief Free Allocated F1 positioning measurement abort
 */
void free_positioning_measurement_abort(f1ap_positioning_measurement_abort_t *msg)
{
  // nothing to free
}

/**
 * @brief Encode F1 positioning measurement failure indication to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_measurement_failure_indication(const f1ap_positioning_measurement_failure_indication_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_initiatingMessage;
  asn1cCalloc(pdu->choice.initiatingMessage, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningMeasurementFailureIndication;
  tmp->criticality = F1AP_Criticality_ignore;
  tmp->value.present = F1AP_InitiatingMessage__value_PR_PositioningMeasurementFailureIndication;
  F1AP_PositioningMeasurementFailureIndication_t *out = &tmp->value.choice.PositioningMeasurementFailureIndication;

  /* mandatory : TransactionID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementFailureIndicationIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_TransactionID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningMeasurementFailureIndicationIEs__value_PR_TransactionID;
  ie1->value.choice.TransactionID = msg->transaction_id;

  /* mandatory : LMF_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementFailureIndicationIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_LMF_MeasurementID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningMeasurementFailureIndicationIEs__value_PR_LMF_MeasurementID;
  ie2->value.choice.LMF_MeasurementID = msg->lmf_measurement_id;

  /* mandatory : RAN_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementFailureIndicationIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_RAN_MeasurementID;
  ie3->criticality = F1AP_Criticality_reject;
  ie3->value.present = F1AP_PositioningMeasurementFailureIndicationIEs__value_PR_RAN_MeasurementID;
  ie3->value.choice.RAN_MeasurementID = msg->ran_measurement_id;

  /* mandatory : Cause */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementFailureIndicationIEs_t, ie4);
  ie4->id = F1AP_ProtocolIE_ID_id_Cause;
  ie4->criticality = F1AP_Criticality_ignore;
  ie4->value.present = F1AP_PositioningMeasurementFailureIndicationIEs__value_PR_Cause;
  ie4->value.choice.Cause = encode_f1ap_cause(msg->cause, msg->cause_value);

  return pdu;
}

/**
 * @brief Decode F1 positioning measurement failure indication
 */
bool decode_positioning_measurement_failure_indication(const F1AP_F1AP_PDU_t *pdu,
                                                       f1ap_positioning_measurement_failure_indication_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningMeasurementFailureIndication_t *in =
      &pdu->choice.initiatingMessage->value.choice.PositioningMeasurementFailureIndication;
  F1AP_PositioningMeasurementFailureIndicationIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementFailureIndicationIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_TransactionID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementFailureIndicationIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_LMF_MeasurementID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementFailureIndicationIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_RAN_MeasurementID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementFailureIndicationIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_Cause, true);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_TransactionID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementFailureIndicationIEs__value_PR_TransactionID);
        out->transaction_id = ie->value.choice.TransactionID;
        break;
      case F1AP_ProtocolIE_ID_id_LMF_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementFailureIndicationIEs__value_PR_LMF_MeasurementID);
        out->lmf_measurement_id = ie->value.choice.LMF_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_RAN_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementFailureIndicationIEs__value_PR_RAN_MeasurementID);
        out->ran_measurement_id = ie->value.choice.RAN_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_Cause:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementFailureIndicationIEs__value_PR_Cause);
        _F1_CHECK_EXP(decode_f1ap_cause(ie->value.choice.Cause, &out->cause, &out->cause_value));
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 positioning measurement failure indication deep copy
 */
f1ap_positioning_measurement_failure_indication_t cp_positioning_measurement_failure_indication(
    const f1ap_positioning_measurement_failure_indication_t *orig)
{
  /* copy all mandatory fields that are not dynamic memory */
  f1ap_positioning_measurement_failure_indication_t cp = {
      .transaction_id = orig->transaction_id,
      .lmf_measurement_id = orig->lmf_measurement_id,
      .ran_measurement_id = orig->ran_measurement_id,
      .cause = orig->cause,
      .cause_value = orig->cause_value,
  };

  return cp;
}

/**
 * @brief F1 positioning measurement failure indication equality check
 */
bool eq_positioning_measurement_failure_indication(const f1ap_positioning_measurement_failure_indication_t *a,
                                                   const f1ap_positioning_measurement_failure_indication_t *b)
{
  _F1_EQ_CHECK_INT(a->transaction_id, b->transaction_id);
  _F1_EQ_CHECK_INT(a->lmf_measurement_id, b->lmf_measurement_id);
  _F1_EQ_CHECK_INT(a->ran_measurement_id, b->ran_measurement_id);
  _F1_EQ_CHECK_INT(a->cause, b->cause);
  _F1_EQ_CHECK_LONG(a->cause_value, b->cause_value);

  return true;
}

/**
 * @brief Free Allocated F1 positioning measurement failure indication
 */
void free_positioning_measurement_failure_indication(f1ap_positioning_measurement_failure_indication_t *msg)
{
  // nothing to free
}

/**
 * @brief Encode F1 positioning measurement update to ASN.1
 */
F1AP_F1AP_PDU_t *encode_positioning_measurement_update(const f1ap_positioning_measurement_update_t *msg)
{
  F1AP_F1AP_PDU_t *pdu = calloc_or_fail(1, sizeof(*pdu));

  /* Message Type */
  pdu->present = F1AP_F1AP_PDU_PR_initiatingMessage;
  asn1cCalloc(pdu->choice.initiatingMessage, tmp);
  tmp->procedureCode = F1AP_ProcedureCode_id_PositioningMeasurementUpdate;
  tmp->criticality = F1AP_Criticality_ignore;
  tmp->value.present = F1AP_InitiatingMessage__value_PR_PositioningMeasurementUpdate;
  F1AP_PositioningMeasurementUpdate_t *out = &tmp->value.choice.PositioningMeasurementUpdate;

  /* mandatory : TransactionID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementUpdateIEs_t, ie1);
  ie1->id = F1AP_ProtocolIE_ID_id_TransactionID;
  ie1->criticality = F1AP_Criticality_reject;
  ie1->value.present = F1AP_PositioningMeasurementUpdateIEs__value_PR_TransactionID;
  ie1->value.choice.TransactionID = msg->transaction_id;

  /* mandatory : LMF_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementUpdateIEs_t, ie2);
  ie2->id = F1AP_ProtocolIE_ID_id_LMF_MeasurementID;
  ie2->criticality = F1AP_Criticality_reject;
  ie2->value.present = F1AP_PositioningMeasurementUpdateIEs__value_PR_LMF_MeasurementID;
  ie2->value.choice.LMF_MeasurementID = msg->lmf_measurement_id;

  /* mandatory : RAN_MeasurementID */
  asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementUpdateIEs_t, ie3);
  ie3->id = F1AP_ProtocolIE_ID_id_RAN_MeasurementID;
  ie3->criticality = F1AP_Criticality_reject;
  ie3->value.present = F1AP_PositioningMeasurementUpdateIEs__value_PR_RAN_MeasurementID;
  ie3->value.choice.RAN_MeasurementID = msg->ran_measurement_id;

  /* optional: SRS Configuration */
  if (msg->srs_configuration) {
    asn1cSequenceAdd(out->protocolIEs.list, F1AP_PositioningMeasurementUpdateIEs_t, ie4);
    ie4->id = F1AP_ProtocolIE_ID_id_SRSConfiguration;
    ie4->criticality = F1AP_Criticality_ignore;
    ie4->value.present = F1AP_PositioningMeasurementUpdateIEs__value_PR_SRSConfiguration;

    uint32_t srs_carrier_list_len = msg->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    for (int i = 0; i < srs_carrier_list_len; i++) {
      asn1cSequenceAdd(ie4->value.choice.SRSConfiguration.sRSCarrier_List.list,
                       F1AP_SRSCarrier_List_Item_t,
                       f1_srs_carrier_list_item);
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item = &msg->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      encode_srs_carrier_list(f1_srs_carrier_list_item, srs_carrier_list_item);
    }
  }

  return pdu;
}

/**
 * @brief Decode F1 Positioning Measurement Update
 */
bool decode_positioning_measurement_update(const F1AP_F1AP_PDU_t *pdu, f1ap_positioning_measurement_update_t *out)
{
  DevAssert(out != NULL);
  memset(out, 0, sizeof(*out));

  F1AP_PositioningMeasurementUpdate_t *in = &pdu->choice.initiatingMessage->value.choice.PositioningMeasurementUpdate;
  F1AP_PositioningMeasurementUpdateIEs_t *ie;

  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementUpdateIEs_t, ie, &in->protocolIEs.list, F1AP_ProtocolIE_ID_id_TransactionID, true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementUpdateIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_LMF_MeasurementID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementUpdateIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_RAN_MeasurementID,
                   true);
  F1AP_LIB_FIND_IE(F1AP_PositioningMeasurementUpdateIEs_t,
                   ie,
                   &in->protocolIEs.list,
                   F1AP_ProtocolIE_ID_id_SRSConfiguration,
                   false);

  for (int i = 0; i < in->protocolIEs.list.count; ++i) {
    ie = in->protocolIEs.list.array[i];
    AssertError(ie != NULL, return false, "in->protocolIEs.list.array[i] is NULL");
    switch (ie->id) {
      case F1AP_ProtocolIE_ID_id_TransactionID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementUpdateIEs__value_PR_TransactionID);
        out->transaction_id = ie->value.choice.TransactionID;
        break;
      case F1AP_ProtocolIE_ID_id_LMF_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementUpdateIEs__value_PR_LMF_MeasurementID);
        out->lmf_measurement_id = ie->value.choice.LMF_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_RAN_MeasurementID:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementUpdateIEs__value_PR_RAN_MeasurementID);
        out->ran_measurement_id = ie->value.choice.RAN_MeasurementID;
        break;
      case F1AP_ProtocolIE_ID_id_SRSConfiguration:
        _F1_EQ_CHECK_INT(ie->value.present, F1AP_PositioningMeasurementUpdateIEs__value_PR_SRSConfiguration);
        out->srs_configuration = calloc_or_fail(1, sizeof(*out->srs_configuration));
        uint32_t srs_carrier_list_len = ie->value.choice.SRSConfiguration.sRSCarrier_List.list.count;
        AssertError(srs_carrier_list_len > 0, return false, "at least 1 SRS carrier list must be present");
        out->srs_configuration->srs_carrier_list.srs_carrier_list_length = srs_carrier_list_len;
        out->srs_configuration->srs_carrier_list.srs_carrier_list_item =
            calloc_or_fail(srs_carrier_list_len, sizeof(*out->srs_configuration->srs_carrier_list.srs_carrier_list_item));
        for (int i = 0; i < srs_carrier_list_len; i++) {
          F1AP_SRSCarrier_List_Item_t *f1_srs_carrier_list_item = ie->value.choice.SRSConfiguration.sRSCarrier_List.list.array[i];
          f1ap_srs_carrier_list_item_t *srs_carrier_list_item = &out->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
          decode_srs_carrier_list(f1_srs_carrier_list_item, srs_carrier_list_item);
        }
        break;
      default:
        PRINT_ERROR("F1AP_ProtocolIE_ID_id %ld unknown, skipping\n", ie->id);
        break;
    }
  }

  return true;
}

/**
 * @brief F1 Positioning Measurement Update deep copy
 */
f1ap_positioning_measurement_update_t cp_positioning_measurement_update(const f1ap_positioning_measurement_update_t *orig)
{
  // copy all mandatory fields that are not dynamic memory
  f1ap_positioning_measurement_update_t cp = {
      .transaction_id = orig->transaction_id,
      .lmf_measurement_id = orig->lmf_measurement_id,
      .ran_measurement_id = orig->ran_measurement_id,
  };

  /* optional: SRS Configuration */
  if (orig->srs_configuration) {
    cp.srs_configuration = calloc_or_fail(1, sizeof(*cp.srs_configuration));
    uint32_t srs_carrier_list_len = orig->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    cp.srs_configuration->srs_carrier_list.srs_carrier_list_length = srs_carrier_list_len;
    cp.srs_configuration->srs_carrier_list.srs_carrier_list_item =
        calloc_or_fail(srs_carrier_list_len, sizeof(*cp.srs_configuration->srs_carrier_list.srs_carrier_list_item));
    for (int i = 0; i < srs_carrier_list_len; i++) {
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_orig =
          &orig->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_cp = &cp.srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      cp_srs_carrier_list(srs_carrier_list_item_cp, srs_carrier_list_item_orig);
    }
  }

  return cp;
}

/**
 * @brief F1 Positioning Measurement Update equality check
 */
bool eq_positioning_measurement_update(const f1ap_positioning_measurement_update_t *a,
                                       const f1ap_positioning_measurement_update_t *b)
{
  _F1_EQ_CHECK_INT(a->transaction_id, b->transaction_id);
  _F1_EQ_CHECK_INT(a->lmf_measurement_id, b->lmf_measurement_id);
  _F1_EQ_CHECK_INT(a->ran_measurement_id, b->ran_measurement_id);

  /* optional: SRS Configuration */
  if ((a->srs_configuration == NULL) != (b->srs_configuration == NULL)) {
    return false;
  }
  if (a->srs_configuration) {
    uint32_t srs_carrier_list_len = a->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    _F1_EQ_CHECK_INT(b->srs_configuration->srs_carrier_list.srs_carrier_list_length, srs_carrier_list_len);
    for (int i = 0; i < srs_carrier_list_len; i++) {
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_a = &a->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item_b = &b->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      _F1_CHECK_EXP(eq_srs_carrier_list(srs_carrier_list_item_a, srs_carrier_list_item_b));
    }
  }

  return true;
}

/**
 * @brief Free Allocated F1 Positioning Measurement Update
 */
void free_positioning_measurement_update(f1ap_positioning_measurement_update_t *msg)
{
  /* SRS Configuration */
  if (msg->srs_configuration) {
    uint32_t srs_carrier_list_len = msg->srs_configuration->srs_carrier_list.srs_carrier_list_length;
    for (int i = 0; i < srs_carrier_list_len; i++) {
      f1ap_srs_carrier_list_item_t *srs_carrier_list_item = &msg->srs_configuration->srs_carrier_list.srs_carrier_list_item[i];
      free(srs_carrier_list_item->uplink_channel_bw_per_scs_list.scs_specific_carrier);

      f1ap_active_ul_bwp_t *active_ul_bwp = &srs_carrier_list_item->active_ul_bwp;
      f1ap_srs_config_t *sRSConfig = &active_ul_bwp->sRSConfig;
      if (sRSConfig->sRSResource_List) {
        f1ap_srs_resource_list_t *srs_resource_list = sRSConfig->sRSResource_List;
        free(srs_resource_list->srs_resource);
        free(sRSConfig->sRSResource_List);
      }
      if (sRSConfig->posSRSResource_List) {
        f1ap_pos_srs_resource_list_t *pos_srs_resource_list = sRSConfig->posSRSResource_List;
        free(pos_srs_resource_list->pos_srs_resource_item);
        free(sRSConfig->posSRSResource_List);
      }
      if (sRSConfig->sRSResourceSet_List) {
        f1ap_srs_resource_set_list_t *srs_resource_set_list = sRSConfig->sRSResourceSet_List;
        uint32_t srs_resource_set_list_length = srs_resource_set_list->srs_resource_set_list_length;
        for (int j = 0; j < srs_resource_set_list_length; j++) {
          f1ap_srs_resource_set_t *srs_resource_set = &srs_resource_set_list->srs_resource_set[j];
          free(srs_resource_set->sRSResourceID_List.srs_resource_id);
        }
        free(srs_resource_set_list->srs_resource_set);
        free(sRSConfig->sRSResourceSet_List);
      }
      if (sRSConfig->posSRSResourceSet_List) {
        f1ap_pos_srs_resource_set_list_t *pos_srs_resource_set_list = sRSConfig->posSRSResourceSet_List;
        uint32_t pos_srs_resource_set_list_length = pos_srs_resource_set_list->pos_srs_resource_set_list_length;
        for (int j = 0; j < pos_srs_resource_set_list_length; j++) {
          f1ap_pos_srs_resource_set_item_t *pos_srs_resource_set = &pos_srs_resource_set_list->pos_srs_resource_set_item[j];
          free(pos_srs_resource_set->possRSResourceID_List.srs_pos_resource_id);
        }
        free(pos_srs_resource_set_list->pos_srs_resource_set_item);
        free(sRSConfig->posSRSResourceSet_List);
      }
    }
    free(msg->srs_configuration->srs_carrier_list.srs_carrier_list_item);
    free(msg->srs_configuration);
  }
}

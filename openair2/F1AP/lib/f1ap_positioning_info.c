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

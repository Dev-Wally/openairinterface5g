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
#include "nrppa_gNB_encoder.h"
#include "nrppa_gNB_itti_messaging.h"
#include "openair3/UTILS/conversions.h"

static void encode_geographical_coordinates(NRPPA_GeographicalCoordinates_t *out, f1ap_geographical_coordinates_t *in)
{
  NRPPA_TRPPositionDefinitionType_t *trp_pos_def_type = &out->tRPPositionDefinitionType;
  f1ap_trp_position_definition_type_t *f1_trp_pos_def_type = &in->tRPPositionDefinitionType;
  switch (f1_trp_pos_def_type->present) {
    case F1AP_TRP_POSITION_DEFINITION_TYPE_PR_NOTHING:
      trp_pos_def_type->present = NRPPA_TRPPositionDefinitionType_PR_NOTHING;
      break;
    case F1AP_TRP_POSITION_DEFINITION_TYPE_PR_DIRECT:
      trp_pos_def_type->present = NRPPA_TRPPositionDefinitionType_PR_direct;
      asn1cCalloc(trp_pos_def_type->choice.direct, direct);
      f1ap_trp_position_direct_t *f1_direct = &f1_trp_pos_def_type->choice.direct;

      if (f1_direct->accuracy.present == F1AP_TRP_POSITION_DIRECT_ACCURACY_PR_TRPPOSITION) {
        f1_direct->accuracy.present = NRPPA_TRPPositionDirectAccuracy_PR_tRPPosition;
        f1ap_access_point_position_t *f1_trp_pos = &f1_direct->accuracy.choice.tRPPosition;
        NRPPA_NG_RANAccessPointPosition_t *trp_pos = direct->accuracy.choice.tRPPosition;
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
        direct->accuracy.present = NRPPA_TRPPositionDirectAccuracy_PR_tRPHAposition;
        f1ap_ngran_high_accuracy_access_point_position_t *f1_trp_ha_pos = &f1_direct->accuracy.choice.tRPHAposition;
        NRPPA_NGRANHighAccuracyAccessPointPosition_t *trp_ha_pos = direct->accuracy.choice.tRPHAposition;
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
        AssertFatal(false, "illegal direct accuracy entry %d\n", f1_direct->accuracy.present);
      }
      break;
    case F1AP_TRP_POSITION_DEFINITION_TYPE_PR_REFERENCED:
      trp_pos_def_type->present = NRPPA_TRPPositionDefinitionType_PR_referenced;
      asn1cCalloc(trp_pos_def_type->choice.referenced, referenced);
      f1ap_trp_position_referenced_t *f1_referenced = &f1_trp_pos_def_type->choice.referenced;
      NRPPA_ReferencePoint_t *referencePoint = &referenced->referencePoint;
      f1ap_reference_point_t *f1_referencePoint = &f1_referenced->referencePoint;

      if (f1_referencePoint->present == F1AP_REFERENCE_POINT_PR_COORDINATEID) {
        referencePoint->present = NRPPA_ReferencePoint_PR_relativeCoordinateID;
        referencePoint->choice.relativeCoordinateID = f1_referencePoint->choice.coordinateID;
      } else if (f1_referencePoint->present == F1AP_REFERENCE_POINT_PR_REFERENCEPOINTCOORDINATE) {
        referencePoint->present = NRPPA_ReferencePoint_PR_referencePointCoordinate;
        f1ap_access_point_position_t *f1_referencePointCoordinate = &f1_referencePoint->choice.referencePointCoordinate;
        asn1cCalloc(referencePoint->choice.referencePointCoordinate, referencePointCoordinate);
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
        referencePoint->present = NRPPA_ReferencePoint_PR_referencePointCoordinateHA;
        f1ap_ngran_high_accuracy_access_point_position_t *f1_referencePointCoordinateHA =
            &f1_referencePoint->choice.referencePointCoordinateHA;
        asn1cCalloc(referencePoint->choice.referencePointCoordinateHA, referencePointCoordinateHA);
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
        AssertFatal(false, "illegal reference point entry %d\n", f1_referencePoint->present);
      }

      NRPPA_TRPReferencePointType_t *referencePointType = &referenced->referencePointType;
      f1ap_trp_reference_point_type_t *f1_referencePointType = &f1_referenced->referencePointType;

      if (f1_referencePointType->present == F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_GEODETIC) {
        referencePointType->present = NRPPA_TRPReferencePointType_PR_tRPPositionRelativeGeodetic;
        asn1cCalloc(referencePointType->choice.tRPPositionRelativeGeodetic, tRPPositionRelativeGeodetic);
        f1ap_relative_geodetic_location_t *f1_tRPPositionRelativeGeodetic =
            &f1_referencePointType->choice.tRPPositionRelativeGeodetic;
        tRPPositionRelativeGeodetic->milli_Arc_SecondUnits = f1_tRPPositionRelativeGeodetic->milli_Arc_SecondUnits;
        tRPPositionRelativeGeodetic->heightUnits = f1_tRPPositionRelativeGeodetic->heightUnits;
        tRPPositionRelativeGeodetic->deltaLatitude = f1_tRPPositionRelativeGeodetic->deltaLatitude;
        tRPPositionRelativeGeodetic->deltaLongitude = f1_tRPPositionRelativeGeodetic->deltaLongitude;
        tRPPositionRelativeGeodetic->deltaHeight = f1_tRPPositionRelativeGeodetic->deltaHeight;

        NRPPA_LocationUncertainty_t *locationUncertainty = &tRPPositionRelativeGeodetic->locationUncertainty;
        f1ap_location_uncertainty_t *f1_locationUncertainty = &f1_tRPPositionRelativeGeodetic->locationUncertainty;
        locationUncertainty->horizontalUncertainty = f1_locationUncertainty->horizontalUncertainty;
        locationUncertainty->horizontalConfidence = f1_locationUncertainty->horizontalConfidence;
        locationUncertainty->verticalUncertainty = f1_locationUncertainty->verticalUncertainty;
        locationUncertainty->verticalConfidence = f1_locationUncertainty->verticalConfidence;
      } else if (f1_referencePointType->present == F1AP_TRP_REFERENCE_POINT_TYPE_PR_TRPPOSITION_RELATIVE_CARTESIAN) {
        referencePointType->present = NRPPA_TRPReferencePointType_PR_tRPPositionRelativeCartesian;
        asn1cCalloc(referencePointType->choice.tRPPositionRelativeCartesian, tRPPositionRelativeCartesian);
        f1ap_relative_cartesian_location_t *f1_tRPPositionRelativeCartesian =
            &f1_referencePointType->choice.tRPPositionRelativeCartesian;
        tRPPositionRelativeCartesian->xYZunit = f1_tRPPositionRelativeCartesian->xYZunit;
        tRPPositionRelativeCartesian->xvalue = f1_tRPPositionRelativeCartesian->xvalue;
        tRPPositionRelativeCartesian->yvalue = f1_tRPPositionRelativeCartesian->yvalue;
        tRPPositionRelativeCartesian->zvalue = f1_tRPPositionRelativeCartesian->zvalue;

        NRPPA_LocationUncertainty_t *locationUncertainty = &tRPPositionRelativeCartesian->locationUncertainty;
        f1ap_location_uncertainty_t *f1_locationUncertainty = &f1_tRPPositionRelativeCartesian->locationUncertainty;
        locationUncertainty->horizontalUncertainty = f1_locationUncertainty->horizontalUncertainty;
        locationUncertainty->horizontalConfidence = f1_locationUncertainty->horizontalConfidence;
        locationUncertainty->verticalUncertainty = f1_locationUncertainty->verticalUncertainty;
        locationUncertainty->verticalConfidence = f1_locationUncertainty->verticalConfidence;
      } else {
        AssertFatal(false, "illegal trp reference point type entry %d\n", f1_referencePoint->present);
      }
      break;
    default:
      AssertFatal(false, "illegal Geographical Coordinates entry\n");
      break;
  }
}

static void encode_trp_info_type_response_item_nrppa(NRPPA_TRPInformationItem_t *out, f1ap_trp_information_type_response_item_t *in)
{
  switch (in->present) {
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NOTHING:
      out->present = NRPPA_TRPInformationItem_PR_NOTHING;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PCI_NR:
      out->present = NRPPA_TRPInformationItem_PR_pCI_NR;
      out->choice.pCI_NR = in->choice.pCI_NR;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NG_RAN_CGI:
      out->present = NRPPA_TRPInformationItem_PR_nG_RAN_CGI;
      asn1cCalloc(out->choice.nG_RAN_CGI, nG_RAN_CGI);
      MCC_MNC_TO_PLMNID(in->choice.nG_RAN_CGI.plmn.mcc,
                        in->choice.nG_RAN_CGI.plmn.mnc,
                        in->choice.nG_RAN_CGI.plmn.mnc_digit_length,
                        &(nG_RAN_CGI->pLMN_Identity));
      nG_RAN_CGI->nG_RANcell.present = NRPPA_NG_RANCell_PR_nR_CellID;
      NR_CELL_ID_TO_BIT_STRING(in->choice.nG_RAN_CGI.nr_cellid, &(nG_RAN_CGI->nG_RANcell.choice.nR_CellID));
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_NRARFCN:
      out->present = NRPPA_TRPInformationItem_PR_aRFCN;
      out->choice.aRFCN = in->choice.nRARFCN;
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_PRSCONFIGURATION:
      out->present = NRPPA_TRPInformationItem_PR_pRSConfiguration;
      AssertFatal(false, "TRP information type response item PRS configuration unsupported\n");
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SSBINFORMATION:
      out->present = NRPPA_TRPInformationItem_PR_sSBinformation;
      AssertFatal(false, "TRP information type response item SSB Information unsupported\n");
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SFNINITIALISATIONTIME:
      out->present = NRPPA_TRPInformationItem_PR_sFNInitialisationTime;
      AssertFatal(false, "TRP information type response item SFN Initialization Time unsupported\n");
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_SPATIALDIRECTIONINFORMATION:
      out->present = NRPPA_TRPInformationItem_PR_spatialDirectionInformation;
      AssertFatal(false, "TRP information type response item Spatial Direction Information unsupported\n");
      break;
    case F1AP_TRP_INFORMATION_TYPE_RESPONSE_ITEM_PR_GEOGRAPHICALCOORDINATES:
      out->present = NRPPA_TRPInformationItem_PR_geographicalCoordinates;
      asn1cCalloc(out->choice.geographicalCoordinates, f1_geo_coord);
      f1ap_geographical_coordinates_t geo_coord = in->choice.geographicalCoordinates;
      encode_geographical_coordinates(f1_geo_coord, &geo_coord);
      break;
    default:
      AssertFatal(false, "received illegal trp information type response item %d\n", in->present);
      break;
  }
}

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

int nrppa_gNB_trp_information_response(instance_t instance, MessageDef *msg_p)
{
  f1ap_trp_information_resp_t *resp = &F1AP_TRP_INFORMATION_RESP(msg_p);
  /*LOG_I(NRPPA,
        "Received TRPInformationResponse info from RRC  transaction_id=%d,  rnti= %04x\n",
        resp->transaction_id,
        resp->nrppa_msg_info.ue_rnti);*/

  LOG_I(NRPPA, "Received TRPInformationResponse info from RRC  transaction_id=%d\n", resp->transaction_id);

  // Prepare NRPPA TRP Information transfer Response
  NRPPA_NRPPA_PDU_t pdu = {0};

  // IE: 9.2.3 Message Type : mandatory
  pdu.present = NRPPA_NRPPA_PDU_PR_successfulOutcome;
  asn1cCalloc(pdu.choice.successfulOutcome, head);
  head->procedureCode = NRPPA_ProcedureCode_id_tRPInformationExchange;
  head->criticality = NRPPA_Criticality_reject;
  head->value.present = NRPPA_SuccessfulOutcome__value_PR_TRPInformationResponse;

  // IE 9.2.4 nrppatransactionID : mandatory
  head->nrppatransactionID = resp->transaction_id; // temp : fix the actual value
  NRPPA_TRPInformationResponse_t *out = &head->value.choice.TRPInformationResponse;

  // IE TRP Information List : mandatory
  {
    asn1cSequenceAdd(out->protocolIEs.list, NRPPA_TRPInformationResponse_IEs_t, ie);
    ie->id = NRPPA_ProtocolIE_ID_id_TRPInformationList;
    ie->criticality = NRPPA_Criticality_ignore;
    ie->value.present = NRPPA_TRPInformationResponse_IEs__value_PR_TRPInformationList;

    uint32_t trp_info_item_len = resp->trp_information_list.trp_information_item_length;
    for (int i = 0; i < trp_info_item_len; i++) {
      // TRPInformationItem (M)
      asn1cSequenceAdd(ie->value.choice.TRPInformationList.list, TRPInformationList__Member, trpinfolist_member);
      f1ap_trp_information_t *f1_tRPInformation = &resp->trp_information_list.trp_information_item[i].tRPInformation;

      trpinfolist_member->tRP_ID = f1_tRPInformation->tRPID;

      NRPPA_TRPInformation_t *trp_info = &trpinfolist_member->tRPInformation;

      f1ap_trp_information_type_response_list_t *f1_tRPInformationTypeResponseList =
          &f1_tRPInformation->tRPInformationTypeResponseList;
      uint8_t trp_info_type_resp_item_len = f1_tRPInformationTypeResponseList->trp_information_type_response_item_length;

      for (int j = 0; j < trp_info_type_resp_item_len; j++) {
        asn1cSequenceAdd(trp_info->list, NRPPA_TRPInformationItem_t, trp_info_item);
        f1ap_trp_information_type_response_item_t *resp_item =
            &f1_tRPInformationTypeResponseList->trp_information_type_response_item[j];
        encode_trp_info_type_response_item_nrppa(trp_info_item, resp_item);
      }
    }
  }

  LOG_I(NRPPA, "Calling encoder for TRPInformationResponse \n");
  // xer_fprint(stdout, &asn_DEF_NRPPA_NRPPA_PDU, &pdu);

  // Encode NRPPA message
  uint8_t *buffer = NULL;
  uint32_t length = 0;
  if (nrppa_gNB_encode_pdu(&pdu, &buffer, &length) < 0) {
    LOG_E(NRPPA, "Failed to encode Uplink NRPPa TRPInformationResponse\n");
    return -1;
  }

  // Forward the NRPPA PDU to NGAP
  // fix the data type
  /*nrppa_f1ap_info_t *info = &resp->nrppa_msg_info;
  if (info->gNB_ue_ngap_id > 0 && info->amf_ue_ngap_id > 0) {
    LOG_D(NRPPA,
          "Sending UplinkUEAssociatedNRPPa (TRPInformationResponse) to NGAP (gNB_ue_ngap_id= %d, amf_ue_ngap_id =%ld)  \n",
          info->gNB_ue_ngap_id,
          info->amf_ue_ngap_id);
    nrppa_gNB_itti_send_uplink_ue_associated(info->instance,
                                                info->gNB_ue_ngap_id,
                                                info->amf_ue_ngap_id,
                                                info->routing_id_buffer,
                                                info->routing_id_length,
                                                buffer,
                                                length);
    return length;
  } else if (info->gNB_ue_ngap_id == -1 && info->amf_ue_ngap_id == -1) {
    LOG_D(NRPPA,
          "Sending UplinkNonUEAssociatedNRPPa (TRPInformationResponse) to NGAP (gNB_ue_ngap_id= %d, amf_ue_ngap_id =%ld)  \n",
          info->gNB_ue_ngap_id,
          info->amf_ue_ngap_id);
    nrppa_gNB_itti_send_uplink_non_ue_associated(info->instance,
                                                   info->routing_id_buffer,
                                                   info->routing_id_length,
                                                   buffer,
                                                   length);
    return length;
  } else {
    LOG_E(NRPPA,"Failed to find context for Uplink NonUE/UE Associated NRPPa TRPInformationResponse\n");
    return -1;
  } */
  return 0; // temp : need to fix
}

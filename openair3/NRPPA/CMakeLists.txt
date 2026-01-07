add_subdirectory(MESSAGES)

set(NRPPA_DIR ${OPENAIR3_DIR}/NRPPA)
include_directories ("${NRPPA_DIR}")
add_library(nrppa
  ${NRPPA_DIR}/nrppa_gNB_TRP_information_transfer_procedures.c
  ${OPENAIR3_DIR}/NRPPA/nrppa_gNB.c
  ${OPENAIR3_DIR}/NRPPA/nrppa_gNB_handlers.c
  ${OPENAIR3_DIR}/NRPPA/nrppa_gNB_decoder.c
  ${OPENAIR3_DIR}/NRPPA/nrppa_gNB_TRP_information_transfer_procedures.c
  ${OPENAIR3_DIR}/NRPPA/nrppa_gNB_encoder.c
  ${OPENAIR3_DIR}/NRPPA/nrppa_gNB_itti_messaging.c
  )
target_link_libraries(nrppa PUBLIC asn1_nrppa)
target_link_libraries(nrppa PRIVATE asn1_lte_rrc_hdrs asn1_nr_rrc_hdrs)

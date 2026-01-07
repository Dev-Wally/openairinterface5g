add_executable(nr-cu-nrppa-test nr-cu-nrppa.c
  ${rrc_h}
  ${nr_rrc_h}
  ${s1ap_h}
  ${OPENAIR_DIR}/executables/softmodem-common.c
  ${PHY_INTERFACE_DIR}/queue_t.c
  )
  
target_link_libraries(nr-cu-nrppa-test PRIVATE
                      CONFIG_LIB ITTI SCTP_CLIENT
                      GTPV1U e1ap f1ap ngap
                      UTIL
                      alg nrppa
                      z dl pthread shlib_loader ${T_LIB}) 
target_link_libraries(nr-cu-nrppa-test PRIVATE asn1_lte_rrc_hdrs asn1_nr_rrc_hdrs)
add_dependencies(nr-cu-nrppa-test params_libconfig)

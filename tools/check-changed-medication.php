<?php
require_once "../../tools/generic_includes.php";

$config =& NDB_Config::singleton();
$db =& Database::singleton();

//check f3
$f3 = $db->pselect("SELECT * FROM f3", array());

foreach ($f3 as $key => $value) {

    if ($value['2_medication_changes'] !== "yes") {
        continue;
    }
    $medications = array(

    "
 2_a_pain_relievers_su                                     "," 
 2_a_pain_relievers_su_other                               "," 
 2_a_pain_relievers_prn                                    "," 
 2_a_pain_relievers_prn_other                              "," 
 2_a_pain_relievers_discontinued                           "," 
 2_a_pain_relievers_discontinued_other                     "," 
 2_b_histamine_su                                          "," 
 2_b_histamine_su_other                                    "," 
 2_b_histamine_prn                                         "," 
 2_b_histamine_prn_other                                   "," 
 2_b_histamine_discontinued                                "," 
 2_b_histamine_discontinued_other                          "," 
 2_c_anticoagulant_su                                      "," 
 2_c_anticoagulant_su_other                                "," 
 2_c_anticoagulant_prn                                     "," 
 2_c_anticoagulant_prn_other                               "," 
 2_c_anticoagulant_discontinued                            "," 
 2_c_anticoagulant_discontinued_other                      "," 
 2_d_corticosteroids_su                                    "," 
 2_d_corticosteroids_su_other                              "," 
 2_d_corticosteroids_prn                                   "," 
 2_d_corticosteroids_prn_other                             "," 
 2_d_corticosteroids_discontinued                          "," 
 2_d_corticosteroids_discontinued_other                    "," 
 2_e_reductase_inhibitors_su                               "," 
 2_e_reductase_inhibitors_su_other                         "," 
 2_e_reductase_inhibitors_prn                              "," 
 2_e_reductase_inhibitors_prn_other                        "," 
 2_e_reductase_inhibitors_discontinued                     "," 
 2_e_reductase_inhibitors_discontinued_other               "," 
 2_f_cardiovascular_su                                     "," 
 2_f_cardiovascular_su_other                               "," 
 2_f_cardiovascular_prn                                    "," 
 2_f_cardiovascular_prn_other                              "," 
 2_f_cardiovascular_discontinued                           "," 
 2_f_cardiovascular_discontinued_other                     "," 
 2_g_hormone_replacement_su                                "," 
 2_g_hormone_replacement_su_other                          "," 
 2_g_hormone_replacement_prn                               "," 
 2_g_hormone_replacement_prn_other                         "," 
 2_g_hormone_replacement_discontinued                      "," 
 2_g_hormone_replacement_discontinued_other                "," 
 2_h_vitamins_su                                           "," 
 2_h_vitamins_su_other                                     "," 
 2_h_vitamins_prn                                          "," 
 2_h_vitamins_prn_other                                    "," 
 2_h_vitamins_discontinued                                 "," 
 2_h_vitamins_discontinued_other                           "," 
 2_i_supplements_su                                        "," 
 2_i_supplements_su_other                                  "," 
 2_i_supplements_prn                                       "," 
 2_i_supplements_prn_other                                 "," 
 2_i_supplements_discontinued                              "," 
 2_i_supplements_discontinued_other                        "," 
 2_j_osteoporosis_su                                       "," 
 2_j_osteoporosis_su_other                                 "," 
 2_j_osteoporosis_prn                                      "," 
 2_j_osteoporosis_prn_other                                "," 
 2_j_osteoporosis_discontinued                             "," 
 2_j_osteoporosis_discontinued_other                       "," 
 2_k_thyroid_su                                            "," 
 2_k_thyroid_su_other                                      "," 
 2_k_thyroid_prn                                           "," 
 2_k_thyroid_prn_other                                     "," 
 2_k_thyroid_discontinued                                  "," 
 2_k_thyroid_discontinued_other                            "," 
 2_l_allergy_su                                            "," 
 2_l_allergy_su_other                                      "," 
 2_l_allergy_prn                                           "," 
 2_l_allergy_prn_other                                     "," 
 2_l_allergy_discontinued                                  "," 
 2_l_allergy_discontinued_other                            "," 
 2_m_diabetes_su                                           "," 
 2_m_diabetes_su_other                                     "," 
 2_m_diabetes_prn                                          "," 
 2_m_diabetes_prn_other                                    "," 
 2_m_diabetes_discontinued                                 "," 
 2_m_diabetes_discontinued_other                           "," 
 2_n_corticosteroids_inhalator_su                          "," 
 2_n_corticosteroids_inhalator_su_other                    "," 
 2_n_corticosteroids_inhalator_prn                         "," 
 2_n_corticosteroids_inhalator_prn_other                   "," 
 2_n_corticosteroids_inhalator_discontinued                "," 
 2_n_corticosteroids_inhalator_discontinued_other          "," 
 2_o_anxiolytics_benzodiazepines_su                        "," 
 2_o_anxiolytics_benzodiazepines_su_other                  "," 
 2_o_anxiolytics_benzodiazepines_prn                       "," 
 2_o_anxiolytics_benzodiazepines_prn_other                 "," 
 2_o_anxiolytics_benzodiazepines_discontinued              "," 
 2_o_anxiolytics_benzodiazepines_discontinued_other        "," 
 2_p_antidepressants_su                                    "," 
 2_p_antidepressants_su_other                              "," 
 2_p_antidepressants_prn                                   "," 
 2_p_antidepressants_prn_other                             "," 
 2_p_antidepressants_discontinued                          "," 
 2_p_antidepressants_discontinued_other                    "," 
 2_q_alpha_a1_su                                           "," 
 2_q_alpha_a1_su_other                                     "," 
 2_q_alpha_a1_prn                                          "," 
 2_q_alpha_a1_prn_other                                    "," 
 2_q_alpha_a1_discontinued                                 "," 
 2_q_alpha_a1_discontinued_other                           "," 
 2_r_su_other                                              "," 
 2_r_prn_other                                             "," 
 2_r_discontinued_other                                    ",

    );

    $valid = false;

    foreach ($medications as $medication) {

        $medication = trim($medication);
        if (!($value[$medication] == "" || $value[$medication] == null || $value[$medication] == "none")) {
            $valid = true;
            break;
        }

    }

    if (!$valid) {
        $pscid = $db->pselectOne("SELECT PSCID FROM f3 JOIN flag USING (CommentID) JOIN session ON (session.id=flag.sessionid) JOIN candidate USING (CandID) WHERE f3.CommentID=:vc", array("vc"=>$value['CommentID']));
        $vl = $db->pselectOne("SELECT Visit_label FROM f3 JOIN flag USING (CommentID) JOIN session ON (session.id=flag.sessionid) WHERE f3.CommentID=:vc", array("vc"=>$value['CommentID']));
        echo "PSCID: $pscid at Visit: $vl said there was a change in medication but none reported!\n";
    }

}



//check baseline
$baseline = $db->pselect("SELECT * FROM baseline", array());

foreach ($baseline as $key => $value) {

    if ($value['3_medication_changes'] !== "yes") {
        continue;
    }
    $medications = array(

    "
3_a_pain_relievers_su                                     "," 
 3_a_pain_relievers_su_other                               "," 
 3_a_pain_relievers_prn                                    "," 
 3_a_pain_relievers_prn_other                              "," 
 3_a_pain_relievers_discontinued                           "," 
 3_a_pain_relievers_discontinued_other                     "," 
 3_b_histamine_su                                          "," 
 3_b_histamine_su_other                                    "," 
 3_b_histamine_prn                                         "," 
 3_b_histamine_prn_other                                   "," 
 3_b_histamine_discontinued                                "," 
 3_b_histamine_discontinued_other                          "," 
 3_c_anticoagulant_su                                      "," 
 3_c_anticoagulant_su_other                                "," 
 3_c_anticoagulant_prn                                     "," 
 3_c_anticoagulant_prn_other                               "," 
 3_c_anticoagulant_discontinued                            "," 
 3_c_anticoagulant_discontinued_other                      "," 
 3_d_corticosteroids_su                                    "," 
 3_d_corticosteroids_su_other                              "," 
 3_d_corticosteroids_prn                                   "," 
 3_d_corticosteroids_prn_other                             "," 
 3_d_corticosteroids_discontinued                          "," 
 3_d_corticosteroids_discontinued_other                    "," 
 3_e_reductase_inhibitors_su                               "," 
 3_e_reductase_inhibitors_su_other                         "," 
 3_e_reductase_inhibitors_prn                              "," 
 3_e_reductase_inhibitors_prn_other                        "," 
 3_e_reductase_inhibitors_discontinued                     "," 
 3_e_reductase_inhibitors_discontinued_other               "," 
 3_f_cardiovascular_su                                     "," 
 3_f_cardiovascular_su_other                               "," 
 3_f_cardiovascular_prn                                    "," 
 3_f_cardiovascular_prn_other                              "," 
 3_f_cardiovascular_discontinued                           "," 
 3_f_cardiovascular_discontinued_other                     "," 
 3_g_hormone_replacement_su                                "," 
 3_g_hormone_replacement_su_other                          "," 
 3_g_hormone_replacement_prn                               "," 
 3_g_hormone_replacement_prn_other                         "," 
 3_g_hormone_replacement_discontinued                      "," 
 3_g_hormone_replacement_discontinued_other                "," 
 3_i_supplements_su                                        "," 
 3_i_supplements_su_other                                  "," 
 3_i_supplements_prn                                       "," 
 3_i_supplements_prn_other                                 "," 
 3_i_supplements_discontinued                              "," 
 3_i_supplements_discontinued_other                        "," 
 3_j_osteoporosis_su                                       "," 
 3_j_osteoporosis_su_other                                 "," 
 3_j_osteoporosis_prn                                      "," 
 3_j_osteoporosis_prn_other                                "," 
 3_j_osteoporosis_discontinued                             "," 
 3_j_osteoporosis_discontinued_other                       "," 
 3_k_thyroid_su                                            "," 
 3_k_thyroid_su_other                                      "," 
 3_k_thyroid_prn                                           "," 
 3_k_thyroid_prn_other                                     "," 
 3_k_thyroid_discontinued                                  "," 
 3_k_thyroid_discontinued_other                            "," 
 3_l_allergy_su                                            "," 
 3_l_allergy_su_other                                      "," 
 3_l_allergy_prn                                           "," 
 3_l_allergy_prn_other                                     "," 
 3_l_allergy_discontinued                                  "," 
 3_l_allergy_discontinued_other                            "," 
 3_m_diabetes_su                                           "," 
 3_m_diabetes_su_other                                     "," 
 3_m_diabetes_prn                                          "," 
 3_m_diabetes_prn_other                                    "," 
 3_m_diabetes_discontinued                                 "," 
 3_m_diabetes_discontinued_other                           "," 
 3_n_corticosteroids_inhalator_su                          "," 
 3_n_corticosteroids_inhalator_su_other                    "," 
 3_n_corticosteroids_inhalator_prn                         "," 
 3_n_corticosteroids_inhalator_prn_other                   "," 
 3_n_corticosteroids_inhalator_discontinued                "," 
 3_n_corticosteroids_inhalator_discontinued_other          "," 
 3_o_anxiolytics_benzodiazepines_su                        "," 
 3_o_anxiolytics_benzodiazepines_su_other                  "," 
 3_o_anxiolytics_benzodiazepines_prn                       "," 
 3_o_anxiolytics_benzodiazepines_prn_other                 "," 
 3_o_anxiolytics_benzodiazepines_discontinued              "," 
 3_o_anxiolytics_benzodiazepines_discontinued_other        "," 
 3_p_antidepressants_su                                    "," 
 3_p_antidepressants_su_other                              "," 
 3_p_antidepressants_prn                                   "," 
 3_p_antidepressants_prn_other                             "," 
 3_p_antidepressants_discontinued                          "," 
 3_p_antidepressants_discontinued_other                    "," 
 3_q_alpha_a1_su                                           "," 
 3_q_alpha_a1_su_other                                     "," 
 3_q_alpha_a1_prn                                          "," 
 3_q_alpha_a1_prn_other                                    "," 
 3_q_alpha_a1_discontinued                                 "," 
 3_q_alpha_a1_discontinued_other                           "," 
 3_r_su_other                                              "," 
 3_r_prn_other                                             "," 
 3_r_discontinued_other                                    ",
    );

    $valid = false;

    foreach ($medications as $medication) {

        $medication = trim($medication);
        if (!($value[$medication] == "" || $value[$medication] == null || $value[$medication] == "none")) {
            $valid = true;
            break;
        }

    }

    if (!$valid) {
        $pscid = $db->pselectOne("SELECT PSCID FROM baseline JOIN flag USING (CommentID) JOIN session ON (session.id=flag.sessionid) JOIN candidate USING (CandID) WHERE baseline.CommentID=:vc", array("vc"=>$value['CommentID']));
        $vl = $db->pselectOne("SELECT Visit_label FROM baseline JOIN flag USING (CommentID) JOIN session ON (session.id=flag.sessionid) WHERE baseline.CommentID=:vc", array("vc"=>$value['CommentID']));
        echo "PSCID: $pscid at Visit: $vl said there was a change in medication but none reported!\n";
    }

}

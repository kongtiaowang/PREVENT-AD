<?php

/*

EL == initial current_med_use form
chronology: EL EN BL TL01 FU03 FU06/TL06 TL09 FU12 TL15 FU18/TL18 TL21 FU24 TL30 FU36 TL42 FU48 TL52 FU60

*/

require_once "../../tools/generic_includes.php";

//this list is to be maintained in order by field query at the bottom
$order = array("EL00", "EN00", "BL00", "TL01", "FU03", "FU06", "TL06", "TL09", "FU12", "TL15", "FU18", "TL18", "TL21", "FU24", "TL30", "FU36", "TL42", "FU48", "TL52", "FU60");

$db = Database::singleton();

function checkup($table, $sessionID) {

$fields = "SELECT flag.CommentID, flag.Data_entry, flag.Administration, Examiner, Data_entry_completion_status, Date_taken, Candidate_Age, 
 2_a_pain_relievers_su                                     , 
 2_a_pain_relievers_su_other                               , 
 2_a_pain_relievers_su_other_status                        , 
 2_a_pain_relievers_prn                                    , 
 2_a_pain_relievers_prn_other                              , 
 2_a_pain_relievers_prn_other_status                       , 
 2_a_pain_relievers_discontinued                           , 
 2_a_pain_relievers_discontinued_other                     , 
 2_a_pain_relievers_discontinued_other_status              , 
 2_b_histamine_su                                          , 
 2_b_histamine_su_other                                    , 
 2_b_histamine_su_other_status                             , 
 2_b_histamine_prn                                         , 
 2_b_histamine_prn_other                                   , 
 2_b_histamine_prn_other_status                            , 
 2_b_histamine_discontinued                                , 
 2_b_histamine_discontinued_other                          , 
 2_b_histamine_discontinued_other_status                   , 
 2_c_anticoagulant_su                                      , 
 2_c_anticoagulant_su_other                                , 
 2_c_anticoagulant_su_other_status                         , 
 2_c_anticoagulant_prn                                     , 
 2_c_anticoagulant_prn_other                               , 
 2_c_anticoagulant_prn_other_status                        , 
 2_c_anticoagulant_discontinued                            , 
 2_c_anticoagulant_discontinued_other                      , 
 2_c_anticoagulant_discontinued_other_status               , 
 2_d_corticosteroids_su                                    , 
 2_d_corticosteroids_su_other                              , 
 2_d_corticosteroids_su_other_status                       , 
 2_d_corticosteroids_prn                                   , 
 2_d_corticosteroids_prn_other                             , 
 2_d_corticosteroids_prn_other_status                      , 
 2_d_corticosteroids_discontinued                          , 
 2_d_corticosteroids_discontinued_other                    , 
 2_d_corticosteroids_discontinued_other_status             , 
 2_e_reductase_inhibitors_su                               , 
 2_e_reductase_inhibitors_su_other                         , 
 2_e_reductase_inhibitors_su_other_status                  , 
 2_e_reductase_inhibitors_prn                              , 
 2_e_reductase_inhibitors_prn_other                        , 
 2_e_reductase_inhibitors_prn_other_status                 , 
 2_e_reductase_inhibitors_discontinued                     , 
 2_e_reductase_inhibitors_discontinued_other               , 
 2_e_reductase_inhibitors_discontinued_other_status        , 
 2_f_cardiovascular_su                                     , 
 2_f_cardiovascular_su_other                               , 
 2_f_cardiovascular_su_other_status                        , 
 2_f_cardiovascular_prn                                    , 
 2_f_cardiovascular_prn_other                              , 
 2_f_cardiovascular_prn_other_status                       , 
 2_f_cardiovascular_discontinued                           , 
 2_f_cardiovascular_discontinued_other                     , 
 2_f_cardiovascular_discontinued_other_status              , 
 2_g_hormone_replacement_su                                , 
 2_g_hormone_replacement_su_other                          , 
 2_g_hormone_replacement_su_other_status                   , 
 2_g_hormone_replacement_prn                               , 
 2_g_hormone_replacement_prn_other                         , 
 2_g_hormone_replacement_prn_other_status                  , 
 2_g_hormone_replacement_discontinued                      , 
 2_g_hormone_replacement_discontinued_other                , 
 2_g_hormone_replacement_discontinued_other_status         , 
 2_h_vitamins_su                                           , 
 2_h_vitamins_su_other                                     , 
 2_h_vitamins_su_other_status                              , 
 2_h_vitamins_prn                                          , 
 2_h_vitamins_prn_other                                    , 
 2_h_vitamins_prn_other_status                             , 
 2_h_vitamins_discontinued                                 , 
 2_h_vitamins_discontinued_other                           , 
 2_h_vitamins_discontinued_other_status                    , 
 2_i_supplements_su                                        , 
 2_i_supplements_su_other                                  , 
 2_i_supplements_su_other_status                           , 
 2_i_supplements_prn                                       , 
 2_i_supplements_prn_other                                 , 
 2_i_supplements_prn_other_status                          , 
 2_i_supplements_discontinued                              , 
 2_i_supplements_discontinued_other                        , 
 2_i_supplements_discontinued_other_status                 , 
 2_j_osteoporosis_su                                       , 
 2_j_osteoporosis_su_other                                 , 
 2_j_osteoporosis_su_other_status                          , 
 2_j_osteoporosis_prn                                      , 
 2_j_osteoporosis_prn_other                                , 
 2_j_osteoporosis_prn_other_status                         , 
 2_j_osteoporosis_discontinued                             , 
 2_j_osteoporosis_discontinued_other                       , 
 2_j_osteoporosis_discontinued_other_status                , 
 2_k_thyroid_su                                            , 
 2_k_thyroid_su_other                                      , 
 2_k_thyroid_su_other_status                               , 
 2_k_thyroid_prn                                           , 
 2_k_thyroid_prn_other                                     , 
 2_k_thyroid_prn_other_status                              , 
 2_k_thyroid_discontinued                                  , 
 2_k_thyroid_discontinued_other                            , 
 2_k_thyroid_discontinued_other_status                     , 
 2_l_allergy_su                                            , 
 2_l_allergy_su_other                                      , 
 2_l_allergy_su_other_status                               , 
 2_l_allergy_prn                                           , 
 2_l_allergy_prn_other                                     , 
 2_l_allergy_prn_other_status                              , 
 2_l_allergy_discontinued                                  , 
 2_l_allergy_discontinued_other                            , 
 2_l_allergy_discontinued_other_status                     , 
 2_m_diabetes_su                                           , 
 2_m_diabetes_su_other                                     , 
 2_m_diabetes_su_other_status                              , 
 2_m_diabetes_prn                                          , 
 2_m_diabetes_prn_other                                    , 
 2_m_diabetes_prn_other_status                             , 
 2_m_diabetes_discontinued                                 , 
 2_m_diabetes_discontinued_other                           , 
 2_m_diabetes_discontinued_other_status                    , 
 2_n_corticosteroids_inhalator_su                          , 
 2_n_corticosteroids_inhalator_su_other                    , 
 2_n_corticosteroids_inhalator_su_other_status             , 
 2_n_corticosteroids_inhalator_prn                         , 
 2_n_corticosteroids_inhalator_prn_other                   , 
 2_n_corticosteroids_inhalator_prn_other_status            , 
 2_n_corticosteroids_inhalator_discontinued                , 
 2_n_corticosteroids_inhalator_discontinued_other          , 
 2_n_corticosteroids_inhalator_discontinued_other_status   , 
 2_o_anxiolytics_benzodiazepines_su                        , 
 2_o_anxiolytics_benzodiazepines_su_other                  , 
 2_o_anxiolytics_benzodiazepines_su_other_status           , 
 2_o_anxiolytics_benzodiazepines_prn                       , 
 2_o_anxiolytics_benzodiazepines_prn_other                 , 
 2_o_anxiolytics_benzodiazepines_prn_other_status          , 
 2_o_anxiolytics_benzodiazepines_discontinued              , 
 2_o_anxiolytics_benzodiazepines_discontinued_other        , 
 2_o_anxiolytics_benzodiazepines_discontinued_other_status , 
 2_p_antidepressants_su                                    , 
 2_p_antidepressants_su_other                              , 
 2_p_antidepressants_su_other_status                       , 
 2_p_antidepressants_prn                                   , 
 2_p_antidepressants_prn_other                             , 
 2_p_antidepressants_prn_other_status                      , 
 2_p_antidepressants_discontinued                          , 
 2_p_antidepressants_discontinued_other                    , 
 2_p_antidepressants_discontinued_other_status             , 
 2_q_alpha_a1_su                                           , 
 2_q_alpha_a1_su_other                                     , 
 2_q_alpha_a1_su_other_status                              , 
 2_q_alpha_a1_prn                                          , 
 2_q_alpha_a1_prn_other                                    , 
 2_q_alpha_a1_prn_other_status                             , 
 2_q_alpha_a1_discontinued                                 , 
 2_q_alpha_a1_discontinued_other                           , 
 2_q_alpha_a1_discontinued_other_status                    , 
 2_r_su_other                                              , 
 2_r_su_other_status                                       , 
 2_r_prn_other                                             , 
 2_r_prn_other_status                                      , 
 2_r_discontinued_other                                    , 
 2_r_discontinued_other_status                             
";
if ($table === "baseline" || $table === "enrollment") {
    $fields = str_replace("2_h_vitamins_su_other                                     ,", "", $fields);
    $fields = str_replace("2_h_vitamins_su_other_status                              ,", "", $fields);
    $fields = str_replace("2_h_vitamins_prn_other                                    ,", "", $fields);
    $fields = str_replace("2_h_vitamins_prn_other_status                             ,", "", $fields);
    $fields = str_replace("2_h_vitamins_discontinued_other                           ,", "", $fields);
    $fields = str_replace("2_h_vitamins_discontinued_other_status                    ,", "", $fields);
    $fields = str_replace("2", "3", $fields);
}

$fields = mapping($fields);

$query = $fields . " FROM $table JOIN flag USING (CommentID) JOIN session ON (flag.sessionID=session.ID) WHERE flag.CommentID NOT LIKE 'DDE%' AND session.ID='" . $sessionID . "'";

global $db;
$row = $db->pselectRow($query, array());

return $row;

}


function mapping($string) {
$string = str_replace("_r_discontinued_other_status ","_r_discontinued_other_status as 18_discontinued_other_status ",$string);
$string = str_replace("_r_discontinued_other ","_r_discontinued_other as 18_discontinued_other ",$string);
$string = str_replace("_r_prn_other_status ","_r_prn_other_status as 18_prn_other_status ",$string);
$string = str_replace("_r_prn_other ","_r_prn_other as 18_prn_other ",$string);
$string = str_replace("_r_su_other_status ","_r_su_other_status as 18_su_other_status ",$string);
$string = str_replace("_r_su_other ","_r_su_other as 18_su_other ",$string);
$string = str_replace("_q_alpha_a1_discontinued_other_status ","_q_alpha_a1_discontinued_other_status as 17_alpha_a1_discontinued_other_status ",$string);
$string = str_replace("_q_alpha_a1_discontinued_other ","_q_alpha_a1_discontinued_other as 17_alpha_a1_discontinued_other ",$string);
$string = str_replace("_q_alpha_a1_discontinued ","_q_alpha_a1_discontinued as 17_alpha_a1_discontinued ",$string);
$string = str_replace("_q_alpha_a1_prn_other_status ","_q_alpha_a1_prn_other_status as 17_alpha_a1_prn_other_status ",$string);
$string = str_replace("_q_alpha_a1_prn_other ","_q_alpha_a1_prn_other as 17_alpha_a1_prn_other ",$string);
$string = str_replace("_q_alpha_a1_prn ","_q_alpha_a1_prn as 17_alpha_a1_prn ",$string);
$string = str_replace("_q_alpha_a1_su_other_status ","_q_alpha_a1_su_other_status as 17_alpha_a1_su_other_status ",$string);
$string = str_replace("_q_alpha_a1_su_other ","_q_alpha_a1_su_other as 17_alpha_a1_su_other ",$string);
$string = str_replace("_q_alpha_a1_su ","_q_alpha_a1_su as 17_alpha_a1_su ",$string);
$string = str_replace("_p_antidepressants_discontinued_other_status ","_p_antidepressants_discontinued_other_status as 16_antidepressants_discontinued_other_status ",$string);
$string = str_replace("_p_antidepressants_discontinued_other ","_p_antidepressants_discontinued_other as 16_antidepressants_discontinued_other ",$string);
$string = str_replace("_p_antidepressants_discontinued ","_p_antidepressants_discontinued as 16_antidepressants_discontinued ",$string);
$string = str_replace("_p_antidepressants_prn_other_status ","_p_antidepressants_prn_other_status as 16_antidepressants_prn_other_status ",$string);
$string = str_replace("_p_antidepressants_prn_other ","_p_antidepressants_prn_other as 16_antidepressants_prn_other ",$string);
$string = str_replace("_p_antidepressants_prn ","_p_antidepressants_prn as 16_antidepressants_prn ",$string);
$string = str_replace("_p_antidepressants_su_other_status ","_p_antidepressants_su_other_status as 16_antidepressants_su_other_status ",$string);
$string = str_replace("_p_antidepressants_su_other ","_p_antidepressants_su_other as 16_antidepressants_su_other ",$string);
$string = str_replace("_p_antidepressants_su ","_p_antidepressants_su as 16_antidepressants_su ",$string);
$string = str_replace("_o_anxiolytics_benzodiazepines_discontinued_other_status ","_o_anxiolytics_benzodiazepines_discontinued_other_status as 15_anxiolytics_benzodiazepines_discontinued_other_status ",$string);
$string = str_replace("_o_anxiolytics_benzodiazepines_discontinued_other ","_o_anxiolytics_benzodiazepines_discontinued_other as 15_anxiolytics_benzodiazepines_discontinued_other ",$string);
$string = str_replace("_o_anxiolytics_benzodiazepines_discontinued ","_o_anxiolytics_benzodiazepines_discontinued as 15_anxiolytics_benzodiazepines_discontinued ",$string);
$string = str_replace("_o_anxiolytics_benzodiazepines_prn_other_status ","_o_anxiolytics_benzodiazepines_prn_other_status as 15_anxiolytics_benzodiazepines_prn_other_status ",$string);
$string = str_replace("_o_anxiolytics_benzodiazepines_prn_other ","_o_anxiolytics_benzodiazepines_prn_other as 15_anxiolytics_benzodiazepines_prn_other ",$string);
$string = str_replace("_o_anxiolytics_benzodiazepines_prn ","_o_anxiolytics_benzodiazepines_prn as 15_anxiolytics_benzodiazepines_prn ",$string);
$string = str_replace("_o_anxiolytics_benzodiazepines_su_other_status ","_o_anxiolytics_benzodiazepines_su_other_status as 15_anxiolytics_benzodiazepines_su_other_status ",$string);
$string = str_replace("_o_anxiolytics_benzodiazepines_su_other ","_o_anxiolytics_benzodiazepines_su_other as 15_anxiolytics_benzodiazepines_su_other ",$string);
$string = str_replace("_o_anxiolytics_benzodiazepines_su ","_o_anxiolytics_benzodiazepines_su as 15_anxiolytics_benzodiazepines_su ",$string);
$string = str_replace("_n_corticosteroids_inhalator_discontinued_other_status ","_n_corticosteroids_inhalator_discontinued_other_status as 14_corticosteroids_inhalator_discontinued_other_status ",$string);
$string = str_replace("_n_corticosteroids_inhalator_discontinued_other ","_n_corticosteroids_inhalator_discontinued_other as 14_corticosteroids_inhalator_discontinued_other ",$string);
$string = str_replace("_n_corticosteroids_inhalator_discontinued ","_n_corticosteroids_inhalator_discontinued as 14_corticosteroids_inhalator_discontinued ",$string);
$string = str_replace("_n_corticosteroids_inhalator_prn_other_status ","_n_corticosteroids_inhalator_prn_other_status as 14_corticosteroids_inhalator_prn_other_status ",$string);
$string = str_replace("_n_corticosteroids_inhalator_prn_other ","_n_corticosteroids_inhalator_prn_other as 14_corticosteroids_inhalator_prn_other ",$string);
$string = str_replace("_n_corticosteroids_inhalator_prn ","_n_corticosteroids_inhalator_prn as 14_corticosteroids_inhalator_prn ",$string);
$string = str_replace("_n_corticosteroids_inhalator_su_other_status ","_n_corticosteroids_inhalator_su_other_status as 14_corticosteroids_inhalator_su_other_status ",$string);
$string = str_replace("_n_corticosteroids_inhalator_su_other ","_n_corticosteroids_inhalator_su_other as 14_corticosteroids_inhalator_su_other ",$string);
$string = str_replace("_n_corticosteroids_inhalator_su ","_n_corticosteroids_inhalator_su as 14_corticosteroids_inhalator_su ",$string);
$string = str_replace("_m_diabetes_discontinued_other_status ","_m_diabetes_discontinued_other_status as 13_diabetes_discontinued_other_status ",$string);
$string = str_replace("_m_diabetes_discontinued_other ","_m_diabetes_discontinued_other as 13_diabetes_discontinued_other ",$string);
$string = str_replace("_m_diabetes_discontinued ","_m_diabetes_discontinued as 13_diabetes_discontinued ",$string);
$string = str_replace("_m_diabetes_prn_other_status ","_m_diabetes_prn_other_status as 13_diabetes_prn_other_status ",$string);
$string = str_replace("_m_diabetes_prn_other ","_m_diabetes_prn_other as 13_diabetes_prn_other ",$string);
$string = str_replace("_m_diabetes_prn ","_m_diabetes_prn as 13_diabetes_prn ",$string);
$string = str_replace("_m_diabetes_su_other_status ","_m_diabetes_su_other_status as 13_diabetes_su_other_status ",$string);
$string = str_replace("_m_diabetes_su_other ","_m_diabetes_su_other as 13_diabetes_su_other ",$string);
$string = str_replace("_m_diabetes_su ","_m_diabetes_su as 13_diabetes_su ",$string);
$string = str_replace("_l_allergy_discontinued_other_status ","_l_allergy_discontinued_other_status as 12_allergy_discontinued_other_status ",$string);
$string = str_replace("_l_allergy_discontinued_other ","_l_allergy_discontinued_other as 12_allergy_discontinued_other ",$string);
$string = str_replace("_l_allergy_discontinued ","_l_allergy_discontinued as 12_allergy_discontinued ",$string);
$string = str_replace("_l_allergy_prn_other_status ","_l_allergy_prn_other_status as 12_allergy_prn_other_status ",$string);
$string = str_replace("_l_allergy_prn_other ","_l_allergy_prn_other as 12_allergy_prn_other ",$string);
$string = str_replace("_l_allergy_prn ","_l_allergy_prn as 12_allergy_prn ",$string);
$string = str_replace("_l_allergy_su_other_status ","_l_allergy_su_other_status as 12_allergy_su_other_status ",$string);
$string = str_replace("_l_allergy_su_other ","_l_allergy_su_other as 12_allergy_su_other ",$string);
$string = str_replace("_l_allergy_su ","_l_allergy_su as 12_allergy_su ",$string);
$string = str_replace("_k_thyroid_discontinued_other_status ","_k_thyroid_discontinued_other_status as 11_thyroid_discontinued_other_status ",$string);
$string = str_replace("_k_thyroid_discontinued_other ","_k_thyroid_discontinued_other as 11_thyroid_discontinued_other ",$string);
$string = str_replace("_k_thyroid_discontinued ","_k_thyroid_discontinued as 11_thyroid_discontinued ",$string);
$string = str_replace("_k_thyroid_prn_other_status ","_k_thyroid_prn_other_status as 11_thyroid_prn_other_status ",$string);
$string = str_replace("_k_thyroid_prn_other ","_k_thyroid_prn_other as 11_thyroid_prn_other ",$string);
$string = str_replace("_k_thyroid_prn ","_k_thyroid_prn as 11_thyroid_prn ",$string);
$string = str_replace("_k_thyroid_su_other_status ","_k_thyroid_su_other_status as 11_thyroid_su_other_status ",$string);
$string = str_replace("_k_thyroid_su_other ","_k_thyroid_su_other as 11_thyroid_su_other ",$string);
$string = str_replace("_k_thyroid_su ","_k_thyroid_su as 11_thyroid_su ",$string);
$string = str_replace("_j_osteoporosis_discontinued_other_status ","_j_osteoporosis_discontinued_other_status as 10_osteoporosis_discontinued_other_status ",$string);
$string = str_replace("_j_osteoporosis_discontinued_other ","_j_osteoporosis_discontinued_other as 10_osteoporosis_discontinued_other ",$string);
$string = str_replace("_j_osteoporosis_discontinued ","_j_osteoporosis_discontinued as 10_osteoporosis_discontinued ",$string);
$string = str_replace("_j_osteoporosis_prn_other_status ","_j_osteoporosis_prn_other_status as 10_osteoporosis_prn_other_status ",$string);
$string = str_replace("_j_osteoporosis_prn_other ","_j_osteoporosis_prn_other as 10_osteoporosis_prn_other ",$string);
$string = str_replace("_j_osteoporosis_prn ","_j_osteoporosis_prn as 10_osteoporosis_prn ",$string);
$string = str_replace("_j_osteoporosis_su_other_status ","_j_osteoporosis_su_other_status as 10_osteoporosis_su_other_status ",$string);
$string = str_replace("_j_osteoporosis_su_other ","_j_osteoporosis_su_other as 10_osteoporosis_su_other ",$string);
$string = str_replace("_j_osteoporosis_su ","_j_osteoporosis_su as 10_osteoporosis_su ",$string);
$string = str_replace("_i_supplements_discontinued_other_status ","_i_supplements_discontinued_other_status as 9_supplements_discontinued_other_status ",$string);
$string = str_replace("_i_supplements_discontinued_other ","_i_supplements_discontinued_other as 9_supplements_discontinued_other ",$string);
$string = str_replace("_i_supplements_discontinued ","_i_supplements_discontinued as 9_supplements_discontinued ",$string);
$string = str_replace("_i_supplements_prn_other_status ","_i_supplements_prn_other_status as 9_supplements_prn_other_status ",$string);
$string = str_replace("_i_supplements_prn_other ","_i_supplements_prn_other as 9_supplements_prn_other ",$string);
$string = str_replace("_i_supplements_prn ","_i_supplements_prn as 9_supplements_prn ",$string);
$string = str_replace("_i_supplements_su_other_status ","_i_supplements_su_other_status as 9_supplements_su_other_status ",$string);
$string = str_replace("_i_supplements_su_other ","_i_supplements_su_other as 9_supplements_su_other ",$string);
$string = str_replace("_i_supplements_su ","_i_supplements_su as 9_supplements_su ",$string);
$string = str_replace("_h_vitamins_discontinued_other_status ","_h_vitamins_discontinued_other_status as 8_vitamins_discontinued_other_status ",$string);
$string = str_replace("_h_vitamins_discontinued_other ","_h_vitamins_discontinued_other as 8_vitamins_discontinued_other ",$string);
$string = str_replace("_h_vitamins_discontinued ","_h_vitamins_discontinued as 8_vitamins_discontinued ",$string);
$string = str_replace("_h_vitamins_prn_other_status ","_h_vitamins_prn_other_status as 8_vitamins_prn_other_status ",$string);
$string = str_replace("_h_vitamins_prn_other ","_h_vitamins_prn_other as 8_vitamins_prn_other ",$string);
$string = str_replace("_h_vitamins_prn ","_h_vitamins_prn as 8_vitamins_prn ",$string);
$string = str_replace("_h_vitamins_su_other_status ","_h_vitamins_su_other_status as 8_vitamins_su_other_status ",$string);
$string = str_replace("_h_vitamins_su_other ","_h_vitamins_su_other as 8_vitamins_su_other ",$string);
$string = str_replace("_h_vitamins_su ","_h_vitamins_su as 8_vitamins_su ",$string);
$string = str_replace("_g_hormone_replacement_discontinued_other_status ","_g_hormone_replacement_discontinued_other_status as 7_hormone_replacement_discontinued_other_status ",$string);
$string = str_replace("_g_hormone_replacement_discontinued_other ","_g_hormone_replacement_discontinued_other as 7_hormone_replacement_discontinued_other ",$string);
$string = str_replace("_g_hormone_replacement_discontinued ","_g_hormone_replacement_discontinued as 7_hormone_replacement_discontinued ",$string);
$string = str_replace("_g_hormone_replacement_prn_other_status ","_g_hormone_replacement_prn_other_status as 7_hormone_replacement_prn_other_status ",$string);
$string = str_replace("_g_hormone_replacement_prn_other ","_g_hormone_replacement_prn_other as 7_hormone_replacement_prn_other ",$string);
$string = str_replace("_g_hormone_replacement_prn ","_g_hormone_replacement_prn as 7_hormone_replacement_prn ",$string);
$string = str_replace("_g_hormone_replacement_su_other_status ","_g_hormone_replacement_su_other_status as 7_hormone_replacement_su_other_status ",$string);
$string = str_replace("_g_hormone_replacement_su_other ","_g_hormone_replacement_su_other as 7_hormone_replacement_su_other ",$string);
$string = str_replace("_g_hormone_replacement_su ","_g_hormone_replacement_su as 7_hormone_replacement_su ",$string);
$string = str_replace("_f_cardiovascular_discontinued_other_status ","_f_cardiovascular_discontinued_other_status as 6_cardiovascular_discontinued_other_status ",$string);
$string = str_replace("_f_cardiovascular_discontinued_other ","_f_cardiovascular_discontinued_other as 6_cardiovascular_discontinued_other ",$string);
$string = str_replace("_f_cardiovascular_discontinued ","_f_cardiovascular_discontinued as 6_cardiovascular_discontinued ",$string);
$string = str_replace("_f_cardiovascular_prn_other_status ","_f_cardiovascular_prn_other_status as 6_cardiovascular_prn_other_status ",$string);
$string = str_replace("_f_cardiovascular_prn_other ","_f_cardiovascular_prn_other as 6_cardiovascular_prn_other ",$string);
$string = str_replace("_f_cardiovascular_prn ","_f_cardiovascular_prn as 6_cardiovascular_prn ",$string);
$string = str_replace("_f_cardiovascular_su_other_status ","_f_cardiovascular_su_other_status as 6_cardiovascular_su_other_status ",$string);
$string = str_replace("_f_cardiovascular_su_other ","_f_cardiovascular_su_other as 6_cardiovascular_su_other ",$string);
$string = str_replace("_f_cardiovascular_su ","_f_cardiovascular_su as 6_cardiovascular_su ",$string);
$string = str_replace("_e_reductase_inhibitors_discontinued_other_status ","_e_reductase_inhibitors_discontinued_other_status as 5_reductase_inhibitors_discontinued_other_status ",$string);
$string = str_replace("_e_reductase_inhibitors_discontinued_other ","_e_reductase_inhibitors_discontinued_other as 5_reductase_inhibitors_discontinued_other ",$string);
$string = str_replace("_e_reductase_inhibitors_discontinued ","_e_reductase_inhibitors_discontinued as 5_reductase_inhibitors_discontinued ",$string);
$string = str_replace("_e_reductase_inhibitors_prn_other_status ","_e_reductase_inhibitors_prn_other_status as 5_reductase_inhibitors_prn_other_status ",$string);
$string = str_replace("_e_reductase_inhibitors_prn_other ","_e_reductase_inhibitors_prn_other as 5_reductase_inhibitors_prn_other ",$string);
$string = str_replace("_e_reductase_inhibitors_prn ","_e_reductase_inhibitors_prn as 5_reductase_inhibitors_prn ",$string);
$string = str_replace("_e_reductase_inhibitors_su_other_status ","_e_reductase_inhibitors_su_other_status as 5_reductase_inhibitors_su_other_status ",$string);
$string = str_replace("_e_reductase_inhibitors_su_other ","_e_reductase_inhibitors_su_other as 5_reductase_inhibitors_su_other ",$string);
$string = str_replace("_e_reductase_inhibitors_su ","_e_reductase_inhibitors_su as 5_reductase_inhibitors_su ",$string);
$string = str_replace("_d_corticosteroids_discontinued_other_status ","_d_corticosteroids_discontinued_other_status as 4_corticosteroids_discontinued_other_status ",$string);
$string = str_replace("_d_corticosteroids_discontinued_other ","_d_corticosteroids_discontinued_other as 4_corticosteroids_discontinued_other ",$string);
$string = str_replace("_d_corticosteroids_discontinued ","_d_corticosteroids_discontinued as 4_corticosteroids_discontinued ",$string);
$string = str_replace("_d_corticosteroids_prn_other_status ","_d_corticosteroids_prn_other_status as 4_corticosteroids_prn_other_status ",$string);
$string = str_replace("_d_corticosteroids_prn_other ","_d_corticosteroids_prn_other as 4_corticosteroids_prn_other ",$string);
$string = str_replace("_d_corticosteroids_prn ","_d_corticosteroids_prn as 4_corticosteroids_prn ",$string);
$string = str_replace("_d_corticosteroids_su_other_status ","_d_corticosteroids_su_other_status as 4_corticosteroids_su_other_status ",$string);
$string = str_replace("_d_corticosteroids_su_other ","_d_corticosteroids_su_other as 4_corticosteroids_su_other ",$string);
$string = str_replace("_d_corticosteroids_su ","_d_corticosteroids_su as 4_corticosteroids_su ",$string);
$string = str_replace("_c_anticoagulant_discontinued_other_status ","_c_anticoagulant_discontinued_other_status as 3_anticoagulant_discontinued_other_status ",$string);
$string = str_replace("_c_anticoagulant_discontinued_other ","_c_anticoagulant_discontinued_other as 3_anticoagulant_discontinued_other ",$string);
$string = str_replace("_c_anticoagulant_discontinued ","_c_anticoagulant_discontinued as 3_anticoagulant_discontinued ",$string);
$string = str_replace("_c_anticoagulant_prn_other_status ","_c_anticoagulant_prn_other_status as 3_anticoagulant_prn_other_status ",$string);
$string = str_replace("_c_anticoagulant_prn_other ","_c_anticoagulant_prn_other as 3_anticoagulant_prn_other ",$string);
$string = str_replace("_c_anticoagulant_prn ","_c_anticoagulant_prn as 3_anticoagulant_prn ",$string);
$string = str_replace("_c_anticoagulant_su_other_status ","_c_anticoagulant_su_other_status as 3_anticoagulant_su_other_status ",$string);
$string = str_replace("_c_anticoagulant_su_other ","_c_anticoagulant_su_other as 3_anticoagulant_su_other ",$string);
$string = str_replace("_c_anticoagulant_su ","_c_anticoagulant_su as 3_anticoagulant_su ",$string);
$string = str_replace("_b_histamine_discontinued_other_status ","_b_histamine_discontinued_other_status as 2_histamine_discontinued_other_status ",$string);
$string = str_replace("_b_histamine_discontinued_other ","_b_histamine_discontinued_other as 2_histamine_discontinued_other ",$string);
$string = str_replace("_b_histamine_discontinued ","_b_histamine_discontinued as 2_histamine_discontinued ",$string);
$string = str_replace("_b_histamine_prn_other_status ","_b_histamine_prn_other_status as 2_histamine_prn_other_status ",$string);
$string = str_replace("_b_histamine_prn_other ","_b_histamine_prn_other as 2_histamine_prn_other ",$string);
$string = str_replace("_b_histamine_prn ","_b_histamine_prn as 2_histamine_prn ",$string);
$string = str_replace("_b_histamine_su_other_status ","_b_histamine_su_other_status as 2_histamine_su_other_status ",$string);
$string = str_replace("_b_histamine_su_other ","_b_histamine_su_other as 2_histamine_su_other ",$string);
$string = str_replace("_b_histamine_su ","_b_histamine_su as 2_histamine_su ",$string);
$string = str_replace("_a_pain_relievers_discontinued_other_status ","_a_pain_relievers_discontinued_other_status as 1_pain_relievers_discontinued_other_status ",$string);
$string = str_replace("_a_pain_relievers_discontinued_other ","_a_pain_relievers_discontinued_other as 1_pain_relievers_discontinued_other ",$string);
$string = str_replace("_a_pain_relievers_discontinued ","_a_pain_relievers_discontinued as 1_pain_relievers_discontinued ",$string);
$string = str_replace("_a_pain_relievers_prn_other_status ","_a_pain_relievers_prn_other_status as 1_pain_relievers_prn_other_status ",$string);
$string = str_replace("_a_pain_relievers_prn_other ","_a_pain_relievers_prn_other as 1_pain_relievers_prn_other ",$string);
$string = str_replace("_a_pain_relievers_prn ","_a_pain_relievers_prn as 1_pain_relievers_prn ",$string);
$string = str_replace("_a_pain_relievers_su_other_status ","_a_pain_relievers_su_other_status as 1_pain_relievers_su_other_status ",$string);
$string = str_replace("_a_pain_relievers_su_other ","_a_pain_relievers_su_other as 1_pain_relievers_su_other ",$string);
$string = str_replace("_a_pain_relievers_su ","_a_pain_relievers_su as 1_pain_relievers_su ",$string);

return $string;

}

function lookup($commentID) {

global $db;
$current_med_use = $db->pselectRow(
"
SELECT current_med_use.CommentID, current_summary, 
 1_pain_relievers_su                                           , 
 1_pain_relievers_su_other                                     , 
 1_pain_relievers_su_other_status                              , 
 1_pain_relievers_su_at_this_timepoint                         , 
 1_pain_relievers_prn                                          , 
 1_pain_relievers_prn_other                                    , 
 1_pain_relievers_prn_other_status                             , 
 1_pain_relievers_prn_at_this_timepoint                        , 
 1_pain_relievers_discontinued                                 , 
 1_pain_relievers_discontinued_other                           , 
 1_pain_relievers_discontinued_other_status                    , 
 2_histamine_su                                                , 
 2_histamine_su_other                                          , 
 2_histamine_su_other_status                                   , 
 2_histamine_su_at_this_timepoint                              , 
 2_histamine_prn                                               , 
 2_histamine_prn_other                                         , 
 2_histamine_prn_other_status                                  , 
 2_histamine_prn_at_this_timepoint                             , 
 2_histamine_discontinued                                      , 
 2_histamine_discontinued_other                                , 
 2_histamine_discontinued_other_status                         , 
 3_anticoagulant_su                                            , 
 3_anticoagulant_su_other                                      , 
 3_anticoagulant_su_other_status                               , 
 3_anticoagulant_su_at_this_timepoint                          , 
 3_anticoagulant_prn                                           , 
 3_anticoagulant_prn_other                                     , 
 3_anticoagulant_prn_other_status                              , 
 3_anticoagulant_prn_at_this_timepoint                         , 
 3_anticoagulant_discontinued                                  , 
 3_anticoagulant_discontinued_other                            , 
 3_anticoagulant_discontinued_other_status                     , 
 4_corticosteroids_su                                          , 
 4_corticosteroids_su_other                                    , 
 4_corticosteroids_su_other_status                             , 
 4_corticosteroids_su_at_this_timepoint                        , 
 4_corticosteroids_prn                                         , 
 4_corticosteroids_prn_other                                   , 
 4_corticosteroids_prn_other_status                            , 
 4_corticosteroids_prn_at_this_timepoint                       , 
 4_corticosteroids_discontinued                                , 
 4_corticosteroids_discontinued_other                          , 
 4_corticosteroids_discontinued_other_status                   , 
 5_reductase_inhibitors_su                                     , 
 5_reductase_inhibitors_su_other                               , 
 5_reductase_inhibitors_su_other_status                        , 
 5_reductase_inhibitors_su_at_this_timepoint                   , 
 5_reductase_inhibitors_prn                                    , 
 5_reductase_inhibitors_prn_other                              , 
 5_reductase_inhibitors_prn_other_status                       , 
 5_reductase_inhibitors_prn_at_this_timepoint                  , 
 5_reductase_inhibitors_discontinued                           , 
 5_reductase_inhibitors_discontinued_other                     , 
 5_reductase_inhibitors_discontinued_other_status              , 
 6_cardiovascular_su                                           , 
 6_cardiovascular_su_other                                     , 
 6_cardiovascular_su_other_status                              , 
 6_cardiovascular_su_at_this_timepoint                         , 
 6_cardiovascular_prn                                          , 
 6_cardiovascular_prn_other                                    , 
 6_cardiovascular_prn_other_status                             , 
 6_cardiovascular_prn_at_this_timepoint                        , 
 6_cardiovascular_discontinued                                 , 
 6_cardiovascular_discontinued_other                           , 
 6_cardiovascular_discontinued_other_status                    , 
 7_hormone_replacement_su                                      , 
 7_hormone_replacement_su_other                                , 
 7_hormone_replacement_su_other_status                         , 
 7_hormone_replacement_su_at_this_timepoint                    , 
 7_hormone_replacement_prn                                     , 
 7_hormone_replacement_prn_other                               , 
 7_hormone_replacement_prn_other_status                        , 
 7_hormone_replacement_prn_at_this_timepoint                   , 
 7_hormone_replacement_discontinued                            , 
 7_hormone_replacement_discontinued_other                      , 
 7_hormone_replacement_discontinued_other_status               , 
 8_vitamins_su                                                 , 
 8_vitamins_su_other                                           , 
 8_vitamins_su_other_status                                    , 
 8_vitamins_su_at_this_timepoint                               , 
 8_vitamins_prn                                                , 
 8_vitamins_prn_other                                          , 
 8_vitamins_prn_other_status                                   , 
 8_vitamins_prn_at_this_timepoint                              , 
 8_vitamins_discontinued                                       , 
 8_vitamins_discontinued_other                                 , 
 8_vitamins_discontinued_other_status                          , 
 9_supplements_su                                              , 
 9_supplements_su_other                                        , 
 9_supplements_su_other_status                                 , 
 9_supplements_su_at_this_timepoint                            , 
 9_supplements_prn                                             , 
 9_supplements_prn_other                                       , 
 9_supplements_prn_other_status                                , 
 9_supplements_prn_at_this_timepoint                           , 
 9_supplements_discontinued                                    , 
 9_supplements_discontinued_other                              , 
 9_supplements_discontinued_other_status                       , 
 10_osteoporosis_su                                            , 
 10_osteoporosis_su_other                                      , 
 10_osteoporosis_su_other_status                               , 
 10_osteoporosis_su_at_this_timepoint                          , 
 10_osteoporosis_prn                                           , 
 10_osteoporosis_prn_other                                     , 
 10_osteoporosis_prn_other_status                              , 
 10_osteoporosis_prn_at_this_timepoint                         , 
 10_osteoporosis_discontinued                                  , 
 10_osteoporosis_discontinued_other                            , 
 10_osteoporosis_discontinued_other_status                     , 
 11_thyroid_su                                                 , 
 11_thyroid_su_other                                           , 
 11_thyroid_su_other_status                                    , 
 11_thyroid_su_at_this_timepoint                               , 
 11_thyroid_prn                                                , 
 11_thyroid_prn_other                                          , 
 11_thyroid_prn_other_status                                   , 
 11_thyroid_prn_at_this_timepoint                              , 
 11_thyroid_discontinued                                       , 
 11_thyroid_discontinued_other                                 , 
 11_thyroid_discontinued_other_status                          , 
 12_allergy_su                                                 , 
 12_allergy_su_other                                           , 
 12_allergy_su_other_status                                    , 
 12_allergy_su_at_this_timepoint                               , 
 12_allergy_prn                                                , 
 12_allergy_prn_other                                          , 
 12_allergy_prn_other_status                                   , 
 12_allergy_prn_at_this_timepoint                              , 
 12_allergy_discontinued                                       , 
 12_allergy_discontinued_other                                 , 
 12_allergy_discontinued_other_status                          , 
 13_diabetes_su                                                , 
 13_diabetes_su_other                                          , 
 13_diabetes_su_other_status                                   , 
 13_diabetes_su_at_this_timepoint                              , 
 13_diabetes_prn                                               , 
 13_diabetes_prn_other                                         , 
 13_diabetes_prn_other_status                                  , 
 13_diabetes_prn_at_this_timepoint                             , 
 13_diabetes_discontinued                                      , 
 13_diabetes_discontinued_other                                , 
 13_diabetes_discontinued_other_status                         , 
 14_corticosteroids_inhalator_su                               , 
 14_corticosteroids_inhalator_su_other                         , 
 14_corticosteroids_inhalator_su_other_status                  , 
 14_corticosteroids_inhalator_su_at_this_timepoint             , 
 14_corticosteroids_inhalator_prn                              , 
 14_corticosteroids_inhalator_prn_other                        , 
 14_corticosteroids_inhalator_prn_other_status                 , 
 14_corticosteroids_inhalator_prn_at_this_timepoint            , 
 14_corticosteroids_inhalator_discontinued                     , 
 14_corticosteroids_inhalator_discontinued_other               , 
 14_corticosteroids_inhalator_discontinued_other_status        , 
 15_anxiolytics_benzodiazepines_su                             , 
 15_anxiolytics_benzodiazepines_su_other                       , 
 15_anxiolytics_benzodiazepines_su_other_status                , 
 15_anxiolytics_benzodiazepines_su_at_this_timepoint           , 
 15_anxiolytics_benzodiazepines_prn                            , 
 15_anxiolytics_benzodiazepines_prn_other                      , 
 15_anxiolytics_benzodiazepines_prn_other_status               , 
 15_anxiolytics_benzodiazepines_prn_at_this_timepoint          , 
 15_anxiolytics_benzodiazepines_discontinued                   , 
 15_anxiolytics_benzodiazepines_discontinued_other             , 
 15_anxiolytics_benzodiazepines_discontinued_other_status      , 
 16_antidepressants_su                                         , 
 16_antidepressants_su_other                                   , 
 16_antidepressants_su_other_status                            , 
 16_antidepressants_su_at_this_timepoint                       , 
 16_antidepressants_prn                                        , 
 16_antidepressants_prn_other                                  , 
 16_antidepressants_prn_other_status                           , 
 16_antidepressants_prn_at_this_timepoint                      , 
 16_antidepressants_discontinued                               , 
 16_antidepressants_discontinued_other                         , 
 16_antidepressants_discontinued_other_status                  , 
 17_alpha_a1_su                                                , 
 17_alpha_a1_su_other                                          , 
 17_alpha_a1_su_other_status                                   , 
 17_alpha_a1_su_at_this_timepoint                              , 
 17_alpha_a1_prn                                               , 
 17_alpha_a1_prn_other                                         , 
 17_alpha_a1_prn_other_status                                  , 
 17_alpha_a1_prn_at_this_timepoint                             , 
 17_alpha_a1_discontinued                                      , 
 17_alpha_a1_discontinued_other                                , 
 17_alpha_a1_discontinued_other_status                         , 
 18_su_other                                                   , 
 18_su_other_status                                            , 
 18_prn_other                                                  , 
 18_prn_other_status                                           , 
 18_discontinued_other                                         , 
 18_discontinued_other_status                                  
FROM current_med_use JOIN flag USING (CommentID) JOIN session ON (flag.sessionID=session.ID) WHERE current_med_use.CommentID LIKE '{$commentID}'", array());

return $current_med_use;

}


$candidates = $db->pselect("SELECT CandID FROM candidate WHERE CandID!=702711 AND CandID!=576695 AND CandID!=175961 AND CandID!=998877", array());

$count = 0;
//algo needs to 'continue' on Administration='None' forms - should be done, see below, but untested
foreach ($candidates as $key => $value) {

    $visitlist = $db->pselect("SELECT Visit_label, Date_visit FROM session WHERE CandID={$value['CandID']} AND Date_visit IS NOT NULL AND Date_visit<='2017-11-27' AND (Visit_label like 'PRE%' OR Visit_label like 'NAP%') AND (SUBSTRING(Visit_label, 6, 2) < 60) AND session.CandID!=702711 AND session.CandID!=576695 AND session.CandID!=175961 AND session.CandID!=998877 ORDER BY Date_visit asc, 
                                CASE
                                    WHEN Visit_label LIKE '%EL00' THEN 1
                                    WHEN Visit_label LIKE '%EN00' THEN 2
                                    WHEN Visit_label LIKE '%BL00' THEN 3
                                    WHEN Visit_label LIKE '%TL01' THEN 4
                                    WHEN Visit_label LIKE '%FU03' THEN 5
                                    WHEN Visit_label LIKE '%FU06' THEN 6
                                    WHEN Visit_label LIKE '%TL06' THEN 7
                                    WHEN Visit_label LIKE '%TL09' THEN 8
                                    WHEN Visit_label LIKE '%FU12' THEN 9
                                    WHEN Visit_label LIKE '%TL15' THEN 10
                                    WHEN Visit_label LIKE '%FU18' THEN 11
                                    WHEN Visit_label LIKE '%TL18' THEN 12
                                    WHEN Visit_label LIKE '%TL21' THEN 13
                                    WHEN Visit_label LIKE '%FU24' THEN 14
                                    WHEN Visit_label LIKE '%TL30' THEN 15
                                    WHEN Visit_label LIKE '%FU36' THEN 16
                                    WHEN Visit_label LIKE '%TL42' THEN 17
                                    WHEN Visit_label LIKE '%FU48' THEN 18
                                    WHEN Visit_label LIKE '%TL52' THEN 19
                                    ELSE 20
                                END
                              ", array());

    if (count($visitlist) === 1) {
        continue;
    }

    $ordered = array();
    foreach ($visitlist as $k => $v) {
        foreach ($order as $needle) {
            if (strpos($v['Visit_label'], $needle) !== false) {
                $ordered[$v['Visit_label']] = $v['Date_visit'];
            }
        }
    }

    $tempvl = "";
    $tempdate = "";
    foreach ($ordered as $vl => $date) {
        if ($tempdate !== $date) {
            $tempvl = $vl;
            $tempdate = $date;
        } else {
            //same date exceptions.
            //211391 NAPEN00&PREFU12 same date but NAPEN00 Administration=None, so should be ok to skip ahead even though NAPEN00 comes before PREFU12
            if (($value['CandID'] != 853177 && $tempvl !== "PREEN00" && $vl !== "PREBL00") && ($value['CandID'] != 211391 && $tempvl !== "NAPEN00" && $vl !== "PREFU12")) {
                fwrite(STDERR, "Visits with same date found for {$value['CandID']}!\n");print_r($ordered);die();
            }
        }
    }

    $uniquevisits = array_unique(array_keys($ordered));
    if (count($uniquevisits) !== count(array_keys($ordered))) {
        fwrite(STDERR, "Duplicate visit found for {$value['CandID']}!\n");print_r($ordered);die();
    }

    //Mainly cuz of YNG candidiates, or irrelevant visits
    if (count($ordered) === 0) {
        continue;
    }

    //keep track of the last current med use form
    //diff the prn, diff the su, maintain any that are not discontinued
    //aggregate each category in the summary?
    $last = array();
    $base = array(
             "1_pain_relievers",
             "2_histamine",
             "3_anticoagulant",
             "4_corticosteroids",
             "5_reductase_inhibitors",
             "6_cardiovascular",
             "7_hormone_replacement",
             "8_vitamins",
             "9_supplements",
             "10_osteoporosis",
             "11_thyroid",
             "12_allergy",
             "13_diabetes",
             "14_corticosteroids_inhalator",
             "15_anxiolytics_benzodiazepines",
             "16_antidepressants",
             "17_alpha_a1",
            );
/*
    $running = array();
    foreach ($base as $b) {
        $su = $b . "_su";
        $prn = $b . "_prn";
        $running[] = array("$su" => array());
        $running[] = array("$prn" => array());
    }
*/
$count = $count + 1;
    foreach ($ordered as $vl => $date) {
        $sidquery = "SELECT ID FROM session WHERE CandID=" . $value['CandID'] . " AND Visit_label='" . $vl . "'";
        $sessionID = $db->pselectOne($sidquery, array());
        $administrationquery = "SELECT Administration FROM flag WHERE SessionID=" . $sessionID . " AND flag.test_name='current_med_use' AND CommentID NOT LIKE 'DDE%'";
        $administration = $db->pselectOne($administrationquery, array());
        if (!($administration === "Partial" || $administration === "All")) {
            continue;
        }
        $commentidquery = "SELECT CommentID FROM flag WHERE SessionID=" . $sessionID . " AND flag.test_name='current_med_use' AND CommentID NOT LIKE 'DDE%'";
        $commentID = $db->pselectOne($commentidquery, array());
        if (empty($last)) {
            $last = lookup($commentID);//echo $commentID;
            foreach ($base as $b) {
                $su = $b . "_su";
                $prn = $b . "_prn";
                $sutimepoint = $su . "_at_this_timepoint";
                $prntimepoint = $prn . "_at_this_timepoint";
                $last[$sutimepoint] = $last[$su];
                $last[$prntimepoint] = $last[$prn];
            }
            $last["current_summary"] = "SU: ";
            foreach ($base as $b) {
                $su = $b . "_su";
                $sutimepoint = $su . "_at_this_timepoint";
                $sutimepointlist = explode("{@}", $last[$sutimepoint]);
                foreach ($sutimepointlist as $s) {
                    if (!empty($s) && $s !== "none" && $s !== "other") {
//                        if (!(strpos($last["current_summary"], 'other;') !== false && $s === "other")) {
                            $last["current_summary"] = $last["current_summary"] . $s . ";";
//                        }
                    }
                }
            }
            $last["current_summary"] = $last["current_summary"] . "PRN: ";
            foreach ($base as $b) {
                $prn = $b . "_prn";
                $prntimepoint = $prn . "_at_this_timepoint";
                $prntimepointlist = explode("{@}", $last[$prntimepoint]);
                foreach ($prntimepointlist as $p) {
                    if (!empty($p) && $p !== "none" && $p !== "other") {
//                        if (!(strpos($last["current_summary"], 'other;') !== false && $p === "other")) {
                            $last["current_summary"] = $last["current_summary"] . $p . ";";
//                        }
                    }
                }
            }
//if ($commentID == "520826MTL064689151561494356585") var_dump($last);
            unset($last['CommentID']);
            $db->update("current_med_use", $last, array("CommentID"=>$commentID));
            $db->update("current_med_use", $last, array("CommentID"=>"DDE_" . $commentID));
            continue;
        }
        $current = lookup($commentID);

/////echo "\n" . $value['CandID'] . " @ " . $vl . " @ " . $sessionID . " @ " . $commentID . "\n";
/////print_r($last);
/////print_r($current);
/////echo "after\n";
//if first, running = last, at this timepoint = running
//merge running su and current's su to $running's su
//array_diff each on current's discontinued => corresponding at_this_timepoint
//running's su = at_this_timepoint

        foreach ($base as $b) {
            $su = $b . "_su";
            $prn = $b . "_prn";
            $dc = $b . "_discontinued";
            $sutimepoint = $su . "_at_this_timepoint";
            $prntimepoint = $prn . "_at_this_timepoint";
            if (empty($last[$sutimepoint]) || $last[$sutimepoint] === "none" || $last[$sutimepoint] === "other") {
                $last[$sutimepoint] = "";
            }
            if (empty($last[$prntimepoint]) || $last[$prntimepoint] === "none" || $last[$prntimepoint] === "other") {
                $last[$prntimepoint] = "";
            }
            if (empty($current[$su]) || $current[$su] === "none" || $current[$su] === "other") {
                $current[$su] = "";
            }
            if (empty($current[$prn]) || $current[$prn] === "none" || $current[$prn] === "other") {
                $current[$prn] = "";
            }
            if (empty($current[$dc]) || $current[$dc] === "none" || $current[$dc] === "other") {
                $current[$dc] = "";
            }
            $tmp_su = array_filter(array_merge(explode("{@}", $last[$sutimepoint]), explode("{@}", $current[$su])));
            $tmp_prn = array_filter(array_merge(explode("{@}", $last[$prntimepoint]), explode("{@}", $current[$prn])));
            if (
//i wonder if these are drugs that they started and discontinued really quickly? as in between the two timepoints that's why it wasn't reported
//but could just be the unscheduled or LP visits
/*
($value['CandID']!=108583 && $vl!=="NAPEN00") //some a_acid
&& ($value['CandID']!=113451 && $vl!=="NAPBL00") //naproxen
&& ($value['CandID']!=115095 && $vl!=="PRETL06") //valsartan
&& ($value['CandID']!=117603 && $vl!=="PREFU12") //celecoxib
&& ($value['CandID']!=122650 && $vl!=="PRETL42") //acetylsalicylic_acid
&& ($value['CandID']!=125043 && $vl!=="NAPTL09") //mirtazipine
&& ($value['CandID']!=139940 && $vl!=="PREFU24") //vit_d
&& ($value['CandID']!=156906 && $vl!=="NAPTL30") //calcium
&& ($value['CandID']!=159332 && $vl!=="PREFU36") //acetylsalicylic_acid
&& ($value['CandID']!=179044 && $vl!=="NAPFU03") //glucosamine
&& ($value['CandID']!=196834 && $vl!=="PRETL18") //omeprazole
&& ($value['CandID']!=199272 && $vl!=="PREEN00") //citalopram
&& ($value['CandID']!=202177 && $vl!=="NAPFU36") //chondroitin
&& ($value['CandID']!=211391 && $vl!=="NAPFU24") //acetylsalicylic_acid
&& ($value['CandID']!=216448 && $vl!=="PREBL00") //naproxen
&& ($value['CandID']!=224125 && $vl!=="NAPFU06") //prednisone
&& ($value['CandID']!=224536 && $vl!=="NAPTL21") //vit_d
&& ($value['CandID']!=250222 && $vl!=="NAPFU48") //vit_d
&& ($value['CandID']!=322960 && $vl!=="NAPTL42") //conjugated_oestrogens
&& ($value['CandID']!=329467 && $vl!=="NAPFU18") //conjugated_oestrogens
&& ($value['CandID']!=396148 && $vl!=="NAPTL01") //rosuvastatin
&& ($value['CandID']!=424955 && $vl!=="NAPTL15") //risedronate
&& ($value['CandID']!=508668 && $vl!=="PRETL30") //venlafaxine
&& ($value['CandID']!=788260 && $vl!=="NAPFU12") //vit_e
&& ($value['CandID']!=882120 && $vl!=="PREFU48") //prednisone
*/
 (true) 
) {
$kount = 0;
              if (!empty($current[$dc]) && !empty(array_diff(explode("{@}", $current[$dc]), $tmp_su))) {
                //echo "DCed an su drug that never started: {$value['CandID']} @ $vl \n"; 
$kount = $kount + 1;// echo "kount: $kount\n";
//                var_dump(explode("{@}", $current[$dc]));var_dump($tmp_su);
//var_dump(array_diff(explode("{@}", $current[$dc]), $tmp_su));die();
              }
              if (!empty($current[$dc]) && !empty(array_diff(explode("{@}", $current[$dc]), $tmp_prn))) {
                //echo "DCed a prn drug that never started: {$value['CandID']} @ $vl \n"; 
$kount = $kount + 1;// echo "kount: $kount\n";
//                var_dump(explode("{@}", $current[$dc]));var_dump($tmp_prn);
//var_dump(array_diff(explode("{@}", $current[$dc]), $tmp_prn));die();
              }
if ($kount == 2) {
echo "DCed a drug(s) that never started: {$value['CandID']} @ $vl \n";
                var_dump(explode("{@}", $current[$dc]));var_dump($tmp_su);
                var_dump(explode("{@}", $current[$dc]));var_dump($tmp_prn);
}
//$ttt = $ttt + 1;
//echo $ttt;
            }
            $current[$sutimepoint] = implode("{@}", array_diff($tmp_su, explode("{@}", $current[$dc])));
            $current[$prntimepoint] = implode("{@}", array_diff($tmp_prn, explode("{@}", $current[$dc])));
//var_dump($tmp_su);var_dump($tmp_prn);var_dump($current[$dc]);var_dump($current[$sutimepoint]);var_dump($current[$prntimepoint]);
//if ($b == "1_pain_relievers") die();

        }

        $current["current_summary"] = "SU: ";
        foreach ($base as $b) {
            $su = $b . "_su";
            $sutimepoint = $su . "_at_this_timepoint";
            $sutimepointlist = explode("{@}", $current[$sutimepoint]);
            foreach ($sutimepointlist as $s) {
                if (!empty($s) && $s !== "none" && $s !== "other") {
//                    if (!(strpos($current["current_summary"], 'other;') !== false && $s === "other")) {
                        $current["current_summary"] = $current["current_summary"] . $s . ";";
//                    }
                }
            }
        }
        $current["current_summary"] = $current["current_summary"] . "PRN: ";
        foreach ($base as $b) {
            $prn = $b . "_prn";
            $prntimepoint = $prn . "_at_this_timepoint";
            $prntimepointlist = explode("{@}", $current[$prntimepoint]);
            foreach ($prntimepointlist as $p) {
                if (!empty($p) && $p !== "none" && $p !== "other") {
//                    if (!(strpos($current["current_summary"], 'other;') !== false && $p === "other")) {
                        $current["current_summary"] = $current["current_summary"] . $p . ";";
//                    }
                }
            }
        }

/*          [17_alpha_a1_su] => 
            [17_alpha_a1_su_at_this_timepoint] => 
            [17_alpha_a1_prn] => 
            [17_alpha_a1_prn_at_this_timepoint] => 
            [17_alpha_a1_discontinued] => 
*/
        unset($current['CommentID']);
        $db->update("current_med_use", $current, array("CommentID"=>$commentID));
        $db->update("current_med_use", $current, array("CommentID"=>"DDE_" . $commentID));
//print_r($current);
//echo "\n";echo "\n";echo "\n";echo "\n";echo "\n";
//if ($count == 7) die();
        $last = $current;
    }

//print_r($ordered);
//if ($count > 5) {
//if ($count == 2) die();
/////echo "new candidate new candidate new candidate\n";
//} $count = $count + 1;

}

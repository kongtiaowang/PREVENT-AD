<?php

/*

EL == initial current_med_use form
chronology: EL EN BL TL01 FU03 FU06/TL06 TL09 FU12 TL15 FU18/TL18 TL21 FU24 TL30 FU36 TL42 FU48 TL52 FU60

*/

require_once "../../tools/generic_includes.php";

$order = array("EN00", "BL00", "TL01", "FU03", "FU06", "TL06", "TL09", "FU12", "TL15", "FU18", "TL18", "TL21", "FU24", "TL30", "FU36", "TL42", "FU48", "TL52", "FU60");

$db = Database::singleton();

function checkup($table, $sessionID) {

$fields = "SELECT flag.CommentID, Examiner, Data_entry_completion_status, Date_taken, Candidate_Age, 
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

$string = str_replace("_a_pain_relievers_su","_a_pain_relievers_su as 1_pain_relievers_su",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);
$string = str_replace("","",$string);

return $string;

}


$current_med_use = $db->pselect(
"
SELECT current_med_use.CommentID, Examiner, Data_entry_completion_status, Date_taken, Candidate_Age, current_summary, 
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
 1_pain_relievers_discontinued_at_this_timepoint               , 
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
 2_histamine_discontinued_at_this_timepoint                    , 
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
 3_anticoagulant_discontinued_at_this_timepoint                , 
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
 4_corticosteroids_discontinued_at_this_timepoint              , 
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
 5_reductase_inhibitors_discontinued_at_this_timepoint         , 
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
 6_cardiovascular_discontinued_at_this_timepoint               , 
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
 7_hormone_replacement_discontinued_at_this_timepoint          , 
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
 8_vitamins_discontinued_at_this_timepoint                     , 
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
 9_supplements_discontinued_at_this_timepoint                  , 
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
 10_osteoporosis_discontinued_at_this_timepoint                , 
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
 11_thyroid_discontinued_at_this_timepoint                     , 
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
 12_allergy_discontinued_at_this_timepoint                     , 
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
 13_diabetes_discontinued_at_this_timepoint                    , 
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
 14_corticosteroids_inhalator_discontinued_at_this_timepoint   , 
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
 15_anxiolytics_benzodiazepines_discontinued_at_this_timepoint , 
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
 16_antidepressants_discontinued_at_this_timepoint             , 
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
 17_alpha_a1_discontinued_at_this_timepoint                    , 
 18_su_other                                                   , 
 18_su_other_status                                            , 
 18_su_other_at_this_timepoint                                 , 
 18_prn_other                                                  , 
 18_prn_other_status                                           , 
 18_prn_other_at_this_timepoint                                , 
 18_discontinued_other                                         , 
 18_discontinued_other_status                                  , 
 18_discontinued_other_at_this_timepoint                       
FROM current_med_use JOIN flag USING (CommentID) JOIN session ON (flag.sessionID=session.ID) WHERE CommentID NOT LIKE 'DDE%' AND session.CandID!=702711 AND session.CandID!=576695 AND session.CandID!=175961 AND session.CandID!=998877
", array());

foreach ($current_med_use as $key => $value) {

    $destination = $db->pselectRow("SELECT sessionID, Visit_label FROM current_med_use JOIN flag USING (CommentID) JOIN session ON (flag.sessionID=session.ID) WHERE current_med_use.CommentID=:commentid AND Visit_label!='PREEL00' AND session.CandID!=702711 AND session.CandID!=576695 AND session.CandID!=175961 AND session.CandID!=998877", array("commentid"=>$value['CommentID']));
    $DDE = "DDE_" . $value['CommentID'];

    //candidate only has PREEL00
    if (empty($destination)) {
        continue;
    }

    if (strpos($destination['Visit_label'], 'EN') !== false) {
        $source = checkup("enrollment", $destination['sessionID']);
    } elseif (strpos($destination['Visit_label'], 'BL') !== false) {
        $source = checkup("baseline", $destination['sessionID']);
    } elseif (strpos($destination['Visit_label'], 'TL') !== false) {
        $source = checkup("telephone_visit", $destination['sessionID']);
    } elseif (strpos($destination['Visit_label'], 'FU') !== false) {
        $source = checkup("f3", $destination['sessionID']);
    } else {
        fwrite(STDERR, "Unknown visit label case for {$destination['Visit_label']}\n");
        exit();
    }

    if (empty($source)) {
        fwrite(STDERR, "No source migration row found for {$destination['Visit_label']}!\n");
        exit();
    }

    unset($source['CommentID']);
    $set = $source;
    $where = array("CommentID"=>$value['CommentID']);
//    $db->update("current_med_use", $set, $where);

    $where = array("CommentID"=>$DDE);
//    $db->update("current_med_use", $set, $where);

}


//if ($count > 5) {
//die();
//} $count = $count + 1;

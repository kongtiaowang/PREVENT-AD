<?php
require_once "NDB_Form.class.inc";
require_once "NDB_Menu_Filter_final_radiological_review.class.inc";

class NDB_Form_final_radiological_review extends NDB_Form
{
    var $__table = 'final_radiological_review';
    var $yesNo = array(NULL=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
    var $sessionID = '';
    var $scoreLabels = array('total_subcortical_small_lesions_left', 'total_subcortical_small_lesions_right',
                   'total_subcortical_medium_lesions_left', 'total_subcortical_medium_lesions_right',
                   'total_subcortical_large_lesions_left', 'total_subcortical_large_leisons_right',
                   'total_subcortical_small_lesions_whole_brain', 
                   'total_subcortical_medium_lesions_whole_brain', 
                   'total_subcortical_large_lesions_whole_brain', 
                   'vascular_load_left', 'vascular_load_right','vascular_load_whole_brain',
                   'total_periventricular_lesions_left', 'total_periventricular_lesions_right', 'total_periventricular_lesions_whole_brain',
                   'total_microbleeds_right_certain', 'total_microbleeds_right_uncertain', 
                   'total_microbleeds_left_certain', 'total_microbleeds_left_uncertain', 
                   'total_microbleeds_whole_brain_certain', 'total_microbleeds_whole_brain_uncertain'
    );


    function _hasAccess() 
    {
        return $this->_has_perm('view_final_radiological_review');
    }
    // Wrapper to get the user object and check the permission.
    function _has_perm($perm)
    {
        $user =& User::singleton();
        if (PEAR::isError($user)) {
            return PEAR::raiseError("User Error: " .$user->getMessage());
        }
        return $user->hasPermission($perm);
    }
    function final_radiological_review()
    {
        $yes_no = array('' => '', '1' => 'Yes', '0' => 'No');
        $exclusionary = array('' => '',
                'exclusionary' => 'Exclusionary',
                'non_exclusionary' => 'Non-Exclusionary'
        );
        $results = array('' => '', 
                         'normal' => 'Normal', 
                         'abnormal' => 'Abnormal');  
        //                 'atypical' => 'Atypical');
        $abnormality = array('' => '',
                            '0' => 'None',
                            '1' => 'Minimal',
                            '2' => 'Mild',
                            '3' => 'Moderate',
                            '4' => 'Marked');

        $DB =& Database::singleton();
        $DB->select("SELECT * FROM examiners WHERE radiologist=True", &$radiologists_q);

        $radiologists[''] = '';
        foreach($radiologists_q as &$row)
        {
            $radiologists[$row['examinerID']] = $row['full_name'];
        }

        $this->form->addElement('select', 'Final_Examiner', 'Radiologist/Reviewer:', $radiologists);
        $this->form->addElement('static', 'CandID', 'DCCID:', 'Unknown');
        $this->form->addElement('static', 'PSCID', 'PSCID:', 'Unknown');
        $this->form->addElement('static', 'Gender', 'Gender:', 'Unknown');
        $this->form->addElement('static', 'Age', 'Age at BL:', 'Unknown');
        $this->form->addElement('static', 'SessionID', 'Session ID:', '');
        $this->form->addElement('static', 'CommentID', 'Comment ID:', '');
        $this->form->addElement('static', 'Visit_label', 'Visit Label:', '');

        $this->form->addElement('static', 'DICOM_Folder_Name', 'DICOM Folder:', 'Unknown');
        $this->form->addElement('static', 'DICOM_ID', 'DICOM ID:', 'Unknown');

        $this->form->addElement('select', 'Review_Done', 'Review Done:', $yes_no);
        $this->form->addElement('select', 'Final_Review_Results', 'Results of Radiology Review:', $results);
        $this->form->addElement('select', 'Final_Exclusionary', 'Exclusionary Status:', $exclusionary);
        $this->form->addElement('textarea', 'Final_Incidental_Findings', 'Description of Incidental Findings (Comments):');
        $this->form->addElement('select', 'Finalized', 'Is review finalized?', $yes_no);

        $this->form->addElement('select', 'Final_Examiner2', 'Radiologist/Reviewer:', $radiologists);
        $this->form->addElement('select', 'Review_Done2', 'Review Done:', $yes_no);
        $this->form->addElement('select', 'Final_Review_Results2', 'Results of Radiology Review:', $results);
        $this->form->addElement('select', 'Final_Exclusionary2', 'Exclusionary Status:', $exclusionary);
        $this->form->addElement('textarea', 'Final_Incidental_Findings2', 'Description of Incidental Findings (Comments):');

        $this->form->addElement('static', 'history', '', '');
        $yes_no_option= array(NULL=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
        $normal_option= array(NULL=>"", "normal"=>"Normal","abnormal"=>"Abnormal", "atypical"=>"Atypical", "not_answered"=>"Not Answered");
        $exclusionaryOrNot = array(NULL=>"", "exclusionary"=>"Exclusionary", "non_exclusionary"=>"Non-Exclusionary", "not_answered"=>"Not Answered");
        $BMBs = array("0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3", "4"=>"4", "5"=>"5", "6"=>"6", "7"=>"7", "8"=>"8", "9"=>"9", "10"=>"10", "11"=>"11", "12"=>"12", "13"=>"13", "14"=>"14", "15"=>"15", "16"=>"16", "17"=>"17", "18"=>"18", "19"=>"19", "20"=>"20", "not_answered"=>"Not Answered");
        $BMBs50 = array("0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3", "4"=>"4", "5"=>"5", "6"=>"6", "7"=>"7", "8"=>"8", "9"=>"9", "10"=>"10", "11"=>"11", "12"=>"12", "13"=>"13", "14"=>"14", "15"=>"15", "16"=>"16", "17"=>"17", "18"=>"18", "19"=>"19", "20"=>"20", "21"=>"21", "22"=>"22", "23"=>"23", "24"=>"24", "25"=>"25", "26"=>"26", "27"=>"27", "28"=>"28", "29"=>"29", "30"=>"30", "31"=>"31", "32"=>"32", "33"=>"33", "34"=>"34", "35"=>"35", "36"=>"36", "37"=>"37", "38"=>"38", "39"=>"39", "40"=>"40", "41"=>"41", "42"=>"42", "43"=>"43", "44"=>"44", "45"=>"45", "46"=>"46", "47"=>"47", "48"=>"48", "49"=>"49", "50"=>"50", "not_answered"=>"Not Answered");
        $fazekas_score = array(NULL=>"", "0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3");

        //These date fields were first not added to $this->dateTimeFields so they weren't saving.
        $this->form->addElement('static', null, '</br>');
        $this->form->addElement('static', null, '</br>');

        $this->form->addElement("select", "T1_review", "Is there any incidental finding in the T1 scan?", $this->yesNo);
        $this->form->addElement('textarea', "T1_findings", $this->indent . "If yes, please describe:", array("T1_review{@}=={@}yes"), "Required if 'Yes' above");
        $this->form->addElement("select", "FLAIR_review", "Is there any incidental finding in the FLAIR scan?", $this->yesNo);
        $this->form->addElement('textarea', "FLAIR_findings", $this->indent . "If yes, please describe:", array("FLAIR_review{@}=={@}yes"), "Required if 'Yes' above");
        $this->form->addElement("select", "GRE_T2_star_review", "Is there any incidental finding in the GRE T2* scan?", $this->yesNo);
        $this->form->addElement('textarea', "GRE_T2_star_findings", $this->indent . "If yes, please describe:", array("GRE_T2_star_review{@}=={@}yes"), "Required if 'Yes' above");
        $this->form->addElement("select", "DTI64_review", "Is there any incidental finding in the 64-direction DTI scan?", $this->yesNo);
        $this->form->addElement('textarea', "DTI64_findings", $this->indent . "If yes, please describe:", array("DTI64_review{@}=={@}yes"), "Required if 'Yes' above");
        $this->form->addElement('textarea', "general_comments", $this->indent . "General comments:", array("general_comments{@}=={@}NEVER_REQUIRED"));
        $this->form->addElement('static', null, '</br>');

        $this->form->addElement('header', null, 'Rotterdam Scan Study (RSS) Scale for White Matter Lesions (WML) Rating');
        $this->form->addElement('static', null, '</br>');
        $this->form->addElement('static', 'flair_desc', '<i>The following section pertains to the FLAIR</i>');
        $this->form->addElement("select", "fazekas_score", "FLAIR White Matter Fazekas score: ", $fazekas_score);
        $this->form->addElement('static', null, '</br>');
        $this->form->addElement("select", "any_WML", "Are there any WMLs?", $yes_no_option);
        $this->form->addElement('static', null, '</br>');

        $this->form->addElement("static", "frontal_subcortical", "<b>Frontal subcortical white matter regions</b>");
        $frontal_subcortical = array("Number of WMLs <3mm"=>array("frontal_white_right_lt3"=>$BMBs50, "frontal_white_left_lt3"=>$BMBs50),
                                     "Number of WMLs 3-10mm"=>array("frontal_white_right_3_10"=>$BMBs50, "frontal_white_left_3_10"=>$BMBs50),
                                     "Number of WMLs >10mm"=>array("frontal_white_right_gt10"=>$BMBs50, "frontal_white_left_gt10"=>$BMBs50));
        $x=1;
        foreach ($frontal_subcortical as $label => $question) {
            $this->form->addElement("static", "frontal_subcortical_h$x", $label);
            $this->tpl_data["questions$x"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $x++;
        }
       
        $this->form->addElement("static", "parietal_subcortical", "<b>Parietal subcortical white matter regions</b>");
        $parietal_subcortical = array("Number of WMLs <3mm"=>array("parietal_white_right_lt3"=>$BMBs50, "parietal_white_left_lt3"=>$BMBs50),
                                     "Number of WMLs 3-10mm"=>array("parietal_white_right_3_10"=>$BMBs50, "parietal_white_left_3_10"=>$BMBs50),
                                     "Number of WMLs >10mm"=>array("parietal_white_right_gt10"=>$BMBs50, "parietal_white_left_gt10"=>$BMBs50));
        foreach ($parietal_subcortical as $label => $question) {
            $this->form->addElement("static", "parietal_subcortical_h$x", $label);
            $this->tpl_data["questions$x"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $x++;
        }
        
        $this->form->addElement("static", "occipital_subcortical", "<b>Occipital subcortical white matter regions</b>");
        $occipital_subcortical = array("Number of WMLs <3mm"=>array("occipital_white_right_lt3"=>$BMBs50, "occipital_white_left_lt3"=>$BMBs50),
                                     "Number of WMLs 3-10mm"=>array("occipital_white_right_3_10"=>$BMBs50, "occipital_white_left_3_10"=>$BMBs50),
                                     "Number of WMLs >10mm"=>array("occipital_white_right_gt10"=>$BMBs50, "occipital_white_left_gt10"=>$BMBs50));
        foreach ($occipital_subcortical as $label => $question) {
            $this->form->addElement("static", "occipital_subcortical_h$x", $label);
            $this->tpl_data["questions$x"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $x++;
        }
        
        $this->form->addElement("static", "temporal_subcortical", "<b>Temporal subcortical white matter regions</b>");
        $temporal_subcortical = array("Number of WMLs <3mm"=>array("temporal_white_right_lt3"=>$BMBs50, "temporal_white_left_lt3"=>$BMBs50),
                                     "Number of WMLs 3-10mm"=>array("temporal_white_right_3_10"=>$BMBs50, "temporal_white_left_3_10"=>$BMBs50),
                                     "Number of WMLs >10mm"=>array("temporal_white_right_gt10"=>$BMBs50, "temporal_white_left_gt10"=>$BMBs50));
        foreach ($temporal_subcortical as $label => $question) {
            $this->form->addElement("static", "temporal_subcortical_h$x", $label);
            $this->tpl_data["questions$x"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $x++;
        }


        $this->form->addElement("static", "whole_brain_subcortical", "<b>Whole brain subcortical white matter regions</b>");
        $whole_brain_subcortical = array("Number of WMLs <3mm"=>array("whole_brain_white_right_lt3"=>$BMBs50, "whole_brain_white_left_lt3"=>$BMBs50),
                                     "Number of WMLs 3-10mm"=>array("whole_brain_white_right_3_10"=>$BMBs50, "whole_brain_white_left_3_10"=>$BMBs50),
                                     "Number of WMLs >10mm"=>array("whole_brain_white_right_gt10"=>$BMBs50, "whole_brain_white_left_gt10"=>$BMBs50));
        foreach ($whole_brain_subcortical as $label => $question) {
            $this->form->addElement("static", "whole_brain_subcortical_h$x", $label);
            $this->tpl_data["questions$x"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $x++;
        }
       
        //Scored fields
        //vascular laod = sum of all (s+m+l) white matter lesions per hemisphere
        $total_subcortical = array("<b>Total # of small lesions</b>"=>array('total_subcortical_small_lesions_right'=>$BMBs50, 'total_subcortical_small_lesions_left'=>$BMBs50), 
                                    "<b>Total # of medium lesions</b>"=>array('total_subcortical_medium_lesions_right'=>$BMBs50, 'total_subcortical_medium_lesions_left'=>$BMBs50), 
                                    "<b>Total # of large lesions</b>"=>array('total_subcortical_large_lesions_right'=>$BMBs50, 'total_subcortical_large_lesions_left'=>$BMBs50), 
                                    "<b>Total # of small lesions, whole brain</b>"=>array('total_subcortical_small_lesions_whole_brain'=>$BMBs50),
                                    "<b>Total # of medium lesions, whole brain</b>"=>array('total_subcortical_medium_lesions_whole_brain'=>$BMBs50),
                                    "<b>Total # of large lesions, whole brain</b>"=>array('total_subcortical_large_lesions_whole_brain'=>$BMBs50),
                                    "<b>Vascular load</b>"=>array('vascular_load_right'=>$BMBs50, 'vascular_load_left'=>$BMBs50),
                                    "<b>Vascular load, whole brain</b>"=>array('vascular_load_whole_brain'=>$BMBs50)
       );

        $z=1;

        foreach ($total_subcortical as $label => $question) {
            $this->form->addElement("static", "total_subcortical_h$z", $label);
            $this->tpl_data["total_subcortical$z"] = $question; 
            foreach ($question as $field=>$values) {
                $this->form->addElement("static", $field);
            }
            $z++;
        }

        $this->form->addElement("static", "periventricular", "<b>Periventricular white matter regions</b>");
        $periventricular = array("Adjacent to lateral horn (frontal capping)"=>array("periventricular_frontal_capping_right"=>$BMBs50, "periventricular_frontal_capping_left"=>$BMBs50),
                                     "Adjacent to lateral wall of lateral ventricles (bands)"=>array("periventricular_bands_right"=>$BMBs50, "periventricular_bands_left"=>$BMBs50),
                                     "Adjacent to occipital horn (occipital capping)"=>array("periventricular_occipital_capping_right"=>$BMBs50, "periventricular_occipital_capping_left"=>$BMBs50),
                                     "<i>Overal degree of WM periventricular lesions</i>"=>array("WM_periventricular_lesions_right"=>$BMBs50, "WM_periventricular_lesions_left"=>$BMBs50));
        foreach ($periventricular as $label => $question) {
            $this->form->addElement("static", "periventricular_h$x", $label);
            $this->tpl_data["questions$x"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $x++;
        }

        //Scored fields
        $total_periventricular = array("<b>Total # of WM periventricular lesions</b>"=>array('total_periventricular_lesions_right'=>$BMBs50, 'total_periventricular_lesions_left'=>$BMBs50), 
                                       "<b>Total # of WM periventricular lesions, whole brain</b>"=>array('total_periventricular_lesions_whole_brain'=>$BMBs50)); 
        $z=1;

        foreach ($total_periventricular as $label => $question) {
            $this->form->addElement("static", "total_periventricular_h$z", $label);
            $this->tpl_data["total_periventricular$z"] = $question;
            foreach ($question as $field=>$values) {
                $this->form->addElement("static", $field, "lal");
            }
        $z++;
        }


        $this->form->addElement('static', null, '</br>');
        $this->form->addElement('static', 't2_desc', '<i>The following section pertains to the GRE T2*</i>');
        $this->form->addElement('static', null, '</br>');

        $this->form->addElement("select", "any_BMBs", "Are there any BMBs?", $yes_no_option);
        $this->form->addElement("select", "1_2_BMBs", "Are there 1-2 BMBs?", $yes_no_option);
        $this->form->addElement("select", "uncertain_BMBs", "Uncertain about any BMBs?", $yes_no_option);
        $this->form->addElement('static', null, '</br>');

        $this->form->addElement("static", "cortex", "<b>Cortex/grey-white junction</b>");
        $cortex = array("Number of BMBs <5mm"=>array("cortex_right_lt5_certain"=>$BMBs, "cortex_right_lt5_uncertain"=>$BMBs, "cortex_left_lt5_certain"=>$BMBs, "cortex_left_lt5_uncertain"=>$BMBs),
                        "Number of BMBs 5-10mm"=>array("cortex_right_5_10_certain"=>$BMBs, "cortex_right_5_10_uncertain"=>$BMBs, "cortex_left_5_10_certain"=>$BMBs, "cortex_left_5_10_uncertain"=>$BMBs)); 
        $y=1;
        foreach ($cortex as $label => $question) {
            $this->form->addElement("static", "cortex_h$y", $label);
            $this->tpl_data["qs$y"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $y++;
        }


        $this->form->addElement("static", "subcortical", "<b>Subcortical white matter</b>");
        $subcortical = array("Number of BMBs <5mm"=>array("subcortical_white_matter_right_lt5_certain"=>$BMBs, "subcortical_white_matter_right_lt5_uncertain"=>$BMBs, "subcortical_white_matter_left_lt5_certain"=>$BMBs, "subcortical_white_matter_left_lt5_uncertain"=>$BMBs),
                             "Number of BMBs 5-10mm"=>array("subcortical_white_matter_right_5_10_certain"=>$BMBs, "subcortical_white_matter_right_5_10_uncertain"=>$BMBs, "subcortical_white_matter_left_5_10_certain"=>$BMBs, "subcortical_white_matter_left_5_10_uncertain"=>$BMBs)); 
        foreach ($subcortical as $label => $question) {
            $this->form->addElement("static", "subcortical_h$y", $label);
            $this->tpl_data["qs$y"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $y++;
        }

        $this->form->addElement("static", "basal", "<b>Basal ganglia grey  matter</b>");
        $basal = array("Number of BMBs <5mm"=>array("basal_ganglia_grey_matter_right_lt5_certain"=>$BMBs, "basal_ganglia_grey_matter_right_lt5_uncertain"=>$BMBs, "basal_ganglia_grey_matter_left_lt5_certain"=>$BMBs, "basal_ganglia_grey_matter_left_lt5_uncertain"=>$BMBs),
                       "Number of BMBs 5-10mm"=>array("basal_ganglia_grey_matter_right_5_10_certain"=>$BMBs, "basal_ganglia_grey_matter_right_5_10_uncertain"=>$BMBs, "basal_ganglia_grey_matter_left_5_10_certain"=>$BMBs, "basal_ganglia_grey_matter_left_5_10_uncertain"=>$BMBs)); 

        foreach ($basal as $label => $question) {
            $this->form->addElement("static", "basal_h$y", $label);
            $this->tpl_data["qs$y"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $y++;
        }

        $this->form->addElement("static", "internal_external", "<b>Internal and external capsule</b>");
        $internal_external = array("Number of BMBs <5mm"=>array("internal_external_capsule_right_lt5_certain"=>$BMBs, "internal_external_capsule_right_lt5_uncertain"=>$BMBs, "internal_external_capsule_left_lt5_certain"=>$BMBs, "internal_external_capsule_left_lt5_uncertain"=>$BMBs),
                             "Number of BMBs 5-10mm"=>array("internal_external_capsule_right_5_10_certain"=>$BMBs, "internal_external_capsule_right_5_10_uncertain"=>$BMBs, "internal_external_capsule_left_5_10_certain"=>$BMBs, "internal_external_capsule_left_5_10_uncertain"=>$BMBs)); 

        foreach ($internal_external as $label => $question) {
            $this->form->addElement("static", "internal_external_h$y", $label);
            $this->tpl_data["qs$y"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $y++;
        }

        $this->form->addElement("static", "thalamus", "<b>Thalamus</b>");
        $thalamus = array("Number of BMBs <5mm"=>array("thalamus_right_lt5_certain"=>$BMBs, "thalamus_right_lt5_uncertain"=>$BMBs, "thalamus_left_lt5_certain"=>$BMBs, "thalamus_left_lt5_uncertain"=>$BMBs),
                          "Number of BMBs 5-10mm"=>array("thalamus_right_5_10_certain"=>$BMBs, "thalamus_right_5_10_uncertain"=>$BMBs, "thalamus_left_5_10_certain"=>$BMBs, "thalamus_left_5_10_uncertain"=>$BMBs)); 

        foreach ($thalamus as $label => $question) {
            $this->form->addElement("static", "thalamus_h$y", $label);
            $this->tpl_data["qs$y"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $y++;
        }

        $this->form->addElement("static", "brainstem", "<b>Brainstem</b>");
        $brainstem = array("Number of BMBs <5mm"=>array("brainstem_right_lt5_certain"=>$BMBs, "brainstem_right_lt5_uncertain"=>$BMBs, "brainstem_left_lt5_certain"=>$BMBs, "brainstem_left_lt5_uncertain"=>$BMBs),
                           "Number of BMBs 5-10mm"=>array("brainstem_right_5_10_certain"=>$BMBs, "brainstem_right_5_10_uncertain"=>$BMBs, "brainstem_left_5_10_certain"=>$BMBs, "brainstem_left_5_10_uncertain"=>$BMBs)); 

        foreach ($brainstem as $label => $question) {
            $this->form->addElement("static", "brainstem_h$y", $label);
            $this->tpl_data["qs$y"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $y++;
        }

        $this->form->addElement("static", "cerebellum", "<b>Cerebellum</b>");
        $cerebellum = array("Number of BMBs <5mm"=>array("cerebellum_right_lt5_certain"=>$BMBs, "cerebellum_right_lt5_uncertain"=>$BMBs, "cerebellum_left_lt5_certain"=>$BMBs, "cerebellum_left_lt5_uncertain"=>$BMBs),
                            "Number of BMBs 5-10mm"=>array("cerebellum_right_5_10_certain"=>$BMBs, "cerebellum_right_5_10_uncertain"=>$BMBs, "cerebellum_left_5_10_certain"=>$BMBs, "cerebellum_left_5_10_uncertain"=>$BMBs)); 

        foreach ($cerebellum as $label => $question) {
            $this->form->addElement("static", "cerebellum_h$y", $label);
            $this->tpl_data["qs$y"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("select", $field, "", $values);
            }
            $y++;
        }

        $this->form->addElement('static', null, '</br>');

        //Scored fields
        $total_microbleeds = array("<b>Total # of microbleeds</b>"=>array("total_microbleeds_right_certain"=>$BMBs, "total_microbleeds_right_uncertain"=>$BMBs, "total_microbleeds_left_certain"=>$BMBs, "total_microbleeds_left_uncertain"=>$BMBs),
                            "<b>Global microbleeds (R+L Certain)</b>"=>array("total_microbleeds_whole_brain_certain"=>$BMBs),
                            "<b>Global microbleeds (R+L Uncertain)</b>"=>array("total_microbleeds_whole_brain_uncertain"=>$BMBs));

        $z=1;
        foreach ($total_microbleeds as $label => $question) {
            $this->form->addElement("static", "total_microbleeds_h$z", $label);
            $this->tpl_data["total_microbleeds$z"]= $question;
            foreach ($question as $field=>$values){
                $this->form->addElement("static", $field, "");
            }
            $z++;
        }

        $this->form->addElement('static', null, '</br>');

        $this->form->addElement('select', 'findings_exclusionary', "If there are incidental findings, are they exclusionary?", $exclusionaryOrNot);
        $this->form->addElement('static', null, '</br>');



        if($this->_has_perm('edit_final_radiological_review') == False)
        {
            $this->form->freeze();
        }




    }

    function _getDefaults()
    {
        if(isset($this->identifier)) 
        {
            $DB =& Database::singleton();
            // Get the basics for the final radiological review
            $DB->selectRow("SELECT * FROM $this->__table WHERE CommentID=" . $DB->quote($this->identifier), &$final_review);

            $DB->selectRow("SELECT r.findings_exclusionary as Original_Review_Results, e.full_name as Original_Examiner, c.PSCID as PSCID, c.Gender as Gender, c.CandID as CandID, s.Visit_Label as Visit_label, substring_index(t.sourcelocation, '/', -1) as DICOM_Folder_Name, f.SessionID as SessionID, f.CommentID as CommentID FROM radiology_review r LEFT JOIN examiners e on (e.ExaminerID=r.Examiner) LEFT JOIN flag f ON (f.CommentID=r.CommentID) LEFT JOIN session s ON (s.ID=f.SessionID) LEFT JOIN candidate c ON (c.CandID=s.CandID) LEFT JOIN tarchive t ON (upper(t.PatientName) LIKE CONCAT(upper(c.PSCID), '_', upper(s.CandID), '_', upper(s.visit_label), '%')) WHERE r.CommentID=" . $DB->quote($this->identifier) . " GROUP by CandID, PSCID, Visit_label, SessionID, CommentID", &$original_review);
         //   $DB->selectRow("SELECT r.Scan_done as Original_Scan_Done, r.review_results as Original_Review_Results, r.exclusionary as Original_Exclusionary, r.Incidental_findings as Original_Incidental_Findings, e.full_name as Original_Examiner, c.PSCID as PSCID, c.CandID as CandID, s.Visit_Label as Visit_label, GROUP_CONCAT(substring_index(t.sourcelocation, '/', -1)) as DICOM_Folder_Name, f.SessionID as SessionID, f.CommentID as CommentID FROM radiology_review r LEFT JOIN examiners e on (e.ExaminerID=r.Examiner) LEFT JOIN flag f ON (f.CommentID=r.CommentID) LEFT JOIN session s ON (s.ID=f.SessionID) LEFT JOIN candidate c ON (c.CandID=s.CandID) LEFT JOIN tarchive t ON (upper(t.PatientName) LIKE CONCAT(upper(c.PSCID), '_', upper(s.CandID), '_', upper(s.visit_label), '%')) WHERE r.CommentID=" . $DB->quote($this->identifier) . " GROUP by CandID, PSCID, Visit_label, SessionID, CommentID", &$original_review);
            $this->sessionID = $original_review['SessionID'];

            $sessionID_gen = $DB->selectOne("SELECT ID from session where CandID = '".$original_review['CandID']."' and Visit_label like '%EL%'");
            $CommentID_gen = $DB->selectOne("SELECT CommentID from flag where Test_name = 'general_medical_history' and SessionID = ".$sessionID_gen); 
            $this->tpl_data['gen_med_comment_id'] = $CommentID_gen;

	    $CommentID_cdr = $DB->selectOne("SELECT CommentID from flag where Test_name = 'cdr' and SessionID = ".$sessionID_gen);
            $this->tpl_data['mri_comment_id'] = $CommentID_cdr;
            $candage = $DB->selectOne("SELECT Candidate_Age as Age from cdr where CommentID = '".$CommentID_cdr."'"); 
            $original_review['Age'] = floor($candage/12);


            $DB->select('SELECT userID, changeDate, col, old, new FROM history WHERE tbl=\'' . $this->__table . '\' AND primaryVals=' . $DB->quote($this->identifier) . ' AND old IS NOT NULL AND old !=\'\' ORDER BY changeDate DESC', &$history );

            foreach($history as &$history_item)
            {
                $history_display .= '<tr><td>' . $history_item['changeDate'] . '</td><td>' . $history_item['userID'] . '</td><td>' . $history_item['col'] . '</td><td>' . _makePretty($history_item['col'], $history_item['old']) . '</td><td>' . _makePretty($history_item['col'], $history_item['new']) . '</td></tr>';
            }
            $defaults = array_merge((array)$final_review, (array)$original_review, array( 'history' => $history_display));

            
            if(($defaults['Final_Review_Results'] !=  $defaults['Final_Review_Results2'] && !empty($defaults['Final_Review_Results2'])) || ($defaults['Final_Exclusionary'] != $defaults['Final_Exclusionary2'] && !empty($defaults['Final_Exclusionary2']))) { 
                $this->tpl_data['conflicts'][] = "Conflict between original and extra review";
            }

            return $defaults;
        }
        return array();
    }


        function score()
        {


        //get the saved scores
        $db =& Database::singleton();
        if(PEAR::isError($db)) {
            return PEAR::raiseError ("Could not connect to database".$db->getMessage());
        }


        $scores = array();

        //subcortical left
        //small
        $subcortical_small_left = $db->pselectRow("SELECT frontal_white_left_lt3, parietal_white_left_lt3, occipital_white_left_lt3, temporal_white_left_lt3 from $this->__table where CommentID=:cid", array("cid"=>$this->identifier)); 
        if (PEAR::isError($subcortical_small_left)) {
            return PEAR::raiseError("Could not retrieve scores: " . $subcortical_small_left->getMessage());
        }

        $scores['total_subcortical_small_lesions_left'] = $subcortical_small_left['frontal_white_left_lt3'] + $subcortical_small_left['parietal_white_left_lt3'] + $subcortical_small_left['occipital_white_left_lt3'] + $subcortical_small_left['temporal_white_left_lt3'];

        //medium
        $subcortical_medium_left = $db->pselectRow("SELECT frontal_white_left_3_10, parietal_white_left_3_10, occipital_white_left_3_10, temporal_white_left_3_10 from $this->__table where CommentID=:cid", array("cid"=>$this->identifier)); 
        if (PEAR::isError($subcortical_medium_left)) {
            return PEAR::raiseError("Could not retrieve scores: " . $subcortical_medium_left->getMessage());
        }

        $scores['total_subcortical_medium_lesions_left'] = $subcortical_medium_left['frontal_white_left_3_10'] + $subcortical_medium_left['parietal_white_left_3_10'] + $subcortical_medium_left['occipital_white_left_3_10'] + $subcortical_medium_left['temporal_white_left_3_10'];

        //large
        $subcortical_large_left = $db->pselectRow("SELECT frontal_white_left_gt10, parietal_white_left_gt10, occipital_white_left_gt10, temporal_white_left_gt10 from $this->__table where CommentID=:cid", array("cid"=>$this->identifier)); 
        if (PEAR::isError($subcortical_large_left)) {
            return PEAR::raiseError("Could not retrieve scores: " . $subcortical_large_left->getMessage());
        }

        $scores['total_subcortical_large_lesions_left'] = $subcortical_large_left['frontal_white_left_gt10'] + $subcortical_large_left['parietal_white_left_gt10'] + $subcortical_large_left['occipital_white_left_gt10'] + $subcortical_large_left['temporal_white_left_gt10'];


        //subcortical right
        //small
        $subcortical_small_right = $db->pselectRow("SELECT frontal_white_right_lt3, parietal_white_right_lt3, occipital_white_right_lt3, temporal_white_right_lt3 from $this->__table where CommentID=:cid", array("cid"=>$this->identifier)); 
        if (PEAR::isError($subcortical_small_right)) {
            return PEAR::raiseError("Could not retrieve scores: " . $subcortical_small_right->getMessage());
        }

        $scores['total_subcortical_small_lesions_right'] = $subcortical_small_right['frontal_white_right_lt3'] + $subcortical_small_right['parietal_white_right_lt3'] + $subcortical_small_right['occipital_white_right_lt3'] + $subcortical_small_right['temporal_white_right_lt3'];


        //medium
        $subcortical_medium_right = $db->pselectRow("SELECT frontal_white_right_3_10, parietal_white_right_3_10, occipital_white_right_3_10, temporal_white_right_3_10 from $this->__table where CommentID=:cid", array("cid"=>$this->identifier)); 
        if (PEAR::isError($subcortical_medium_right)) {
            return PEAR::raiseError("Could not retrieve scores: " . $subcortical_medium_right->getMessage());
        }

        $scores['total_subcortical_medium_lesions_right'] = $subcortical_medium_right['frontal_white_right_3_10'] + $subcortical_medium_right['parietal_white_right_3_10'] + $subcortical_medium_right['occipital_white_right_3_10'] + $subcortical_medium_right['temporal_white_right_3_10'];

        //large
        $subcortical_large_right = $db->pselectRow("SELECT frontal_white_right_gt10, parietal_white_right_gt10, occipital_white_right_gt10, temporal_white_right_gt10 from $this->__table where CommentID=:cid", array("cid"=>$this->identifier)); 
        if (PEAR::isError($subcortical_large_right)) {
            return PEAR::raiseError("Could not retrieve scores: " . $subcortical_large_right->getMessage());
        }

        $scores['total_subcortical_large_lesions_right'] = $subcortical_large_right['frontal_white_right_gt10'] + $subcortical_large_right['parietal_white_right_gt10'] + $subcortical_large_right['occipital_white_right_gt10'] + $subcortical_large_right['temporal_white_right_gt10'];

        //overall
        $scores['total_subcortical_small_lesions_whole_brain'] = $scores['total_subcortical_small_lesions_left'] + $scores['total_subcortical_small_lesions_right']; 
        $scores['total_subcortical_medium_lesions_whole_brain'] = $scores['total_subcortical_medium_lesions_left'] + $scores['total_subcortical_medium_lesions_right']; 
        $scores['total_subcortical_large_lesions_whole_brain'] = $scores['total_subcortical_large_lesions_left'] + $scores['total_subcortical_large_lesions_right']; 
        $scores['vascular_load_left'] = $scores['total_subcortical_small_lesions_left'] + $scores['total_subcortical_medium_lesions_left'] + $scores['total_subcortical_large_lesions_left'];
        $scores['vascular_load_right'] = $scores['total_subcortical_small_lesions_right'] + $scores['total_subcortical_medium_lesions_right'] + $scores['total_subcortical_large_lesions_right'];
        $scores['vascular_load_whole_brain'] = $scores['vascular_load_left'] + $scores['vascular_load_right'];


        //periventricular lesions
        $periventricular_left = $db->pselectRow("SELECT periventricular_frontal_capping_left, periventricular_bands_left, periventricular_occipital_capping_left from $this->__table where CommentID=:cid", array("cid"=>$this->identifier));
        if (PEAR::isError($periventricular_left)) {
            return PEAR::raiseError("Could not retrieve scores: " . $periventricular_left->getMessage());
        }

        $scores['total_periventricular_lesions_left'] = $periventricular_left['periventricular_frontal_capping_left'] + $periventricular_left['periventricular_bands_left'] + $periventricular_left['periventricular_occipital_capping_left'];

        $periventricular_right = $db->pselectRow("SELECT periventricular_frontal_capping_right, periventricular_bands_right, periventricular_occipital_capping_right from $this->__table where CommentID=:cid", array("cid"=>$this->identifier));
        if (PEAR::isError($periventricular_right)) {
            return PEAR::raiseError("Could not retrieve scores: " . $periventricular_right->getMessage());
        }

        $scores['total_periventricular_lesions_right'] = $periventricular_right['periventricular_frontal_capping_right'] + $periventricular_right['periventricular_bands_right'] + $periventricular_right['periventricular_occipital_capping_right'];
        $scores['total_periventricular_lesions_whole_brain'] = $scores['total_periventricular_lesions_left'] + $scores['total_periventricular_lesions_right'];


        //BOMBs
        //right certain
        $right_certain = $db->pselectRow("SELECT cortex_right_lt5_certain, cortex_right_5_10_certain, 
                                        subcortical_white_matter_right_lt5_certain, subcortical_white_matter_right_5_10_certain,
                                        basal_ganglia_grey_matter_right_lt5_certain, basal_ganglia_grey_matter_right_5_10_certain,
                                        internal_external_capsule_right_lt5_certain, internal_external_capsule_right_5_10_certain,
                                        thalamus_right_lt5_certain, thalamus_right_5_10_certain, 
                                        brainstem_right_lt5_certain, brainstem_right_5_10_certain, 
                                        cerebellum_right_lt5_certain, cerebellum_right_5_10_certain from $this->__table where CommentID=:cid", array("cid"=>$this->identifier));
        if (PEAR::isError($right_certain)) {
            return PEAR::raiseError("Could not retrieve scores: " . $right_certain->getMessage());
        }

        $scores['total_microbleeds_right_certain'] = 0;
        foreach ($right_certain as $field=>$value) {
            $scores['total_microbleeds_right_certain'] += $right_certain[$field];
        }

        //right uncertain
        $right_uncertain = $db->pselectRow("SELECT cortex_right_lt5_uncertain, cortex_right_5_10_uncertain, 
                                        subcortical_white_matter_right_lt5_uncertain, subcortical_white_matter_right_5_10_uncertain,
                                        basal_ganglia_grey_matter_right_lt5_uncertain, basal_ganglia_grey_matter_right_5_10_uncertain,
                                        internal_external_capsule_right_lt5_uncertain, internal_external_capsule_right_5_10_uncertain,
                                        thalamus_right_lt5_uncertain, thalamus_right_5_10_uncertain, 
                                        brainstem_right_lt5_uncertain, brainstem_right_5_10_uncertain, 
                                        cerebellum_right_lt5_uncertain, cerebellum_right_5_10_uncertain from $this->__table where CommentID=:cid", array("cid"=>$this->identifier));
        if (PEAR::isError($right_uncertain)) {
            return PEAR::raiseError("Could not retrieve scores: " . $right_uncertain->getMessage());
        }

        $scores['total_microbleeds_right_uncertain'] = 0;
        foreach ($right_uncertain as $field=>$value) {
            $scores['total_microbleeds_right_uncertain'] += $right_uncertain[$field];
        }

        //left certain
        $left_certain = $db->pselectRow("SELECT cortex_left_lt5_certain, cortex_left_5_10_certain, 
                                        subcortical_white_matter_left_lt5_certain, subcortical_white_matter_left_5_10_certain,
                                        basal_ganglia_grey_matter_left_lt5_certain, basal_ganglia_grey_matter_left_5_10_certain,
                                        internal_external_capsule_left_lt5_certain, internal_external_capsule_left_5_10_certain,
                                        thalamus_left_lt5_certain, thalamus_left_5_10_certain, 
                                        brainstem_left_lt5_certain, brainstem_left_5_10_certain, 
                                        cerebellum_left_lt5_certain, cerebellum_left_5_10_certain from $this->__table where CommentID=:cid", array("cid"=>$this->identifier));
        if (PEAR::isError($left_certain)) {
            return PEAR::raiseError("Could not retrieve scores: " . $left_certain->getMessage());
        }

        $scores['total_microbleeds_left_certain'] = 0;
        foreach ($left_certain as $field=>$value) {
            $scores['total_microbleeds_left_certain'] += $left_certain[$field];
        }

        //left uncertain
        $left_uncertain = $db->pselectRow("SELECT cortex_left_lt5_uncertain, cortex_left_5_10_uncertain, 
                                        subcortical_white_matter_left_lt5_uncertain, subcortical_white_matter_left_5_10_uncertain,
                                        basal_ganglia_grey_matter_left_lt5_uncertain, basal_ganglia_grey_matter_left_5_10_uncertain,
                                        internal_external_capsule_left_lt5_uncertain, internal_external_capsule_left_5_10_uncertain,
                                        thalamus_left_lt5_uncertain, thalamus_left_5_10_uncertain, 
                                        brainstem_left_lt5_uncertain, brainstem_left_5_10_uncertain, 
                                        cerebellum_left_lt5_uncertain, cerebellum_left_5_10_uncertain from $this->__table where CommentID=:cid", array("cid"=>$this->identifier));
        if (PEAR::isError($left_uncertain)) {
            return PEAR::raiseError("Could not retrieve scores: " . $left_uncertain->getMessage());
        }
    
        $scores['total_microbleeds_left_uncertain'] = 0;
        foreach ($left_uncertain as $field=>$value) {
            $scores['total_microbleeds_left_uncertain'] += $left_uncertain[$field];
        }

        $scores['total_microbleeds_whole_brain_certain'] = $scores['total_microbleeds_left_certain'] + $scores['total_microbleeds_right_certain'];
        $scores['total_microbleeds_whole_brain_uncertain'] = $scores['total_microbleeds_left_uncertain'] + $scores['total_microbleeds_right_uncertain'];

        // save scores
        $resultScores = $db->update($this->__table, $scores, array("CommentID"=>$this->identifier));
        if($db->isError($resultScores)) {
            return PEAR::raiseError("Could not save total score: ". $resultScores->getMessage());
        }
        return $scores;
    }


    function _process($values)
    {
        if(!is_array($values) || count($values) == 0 || $this->_has_perm('edit_final_radiological_review') == False) 
        {
            return true;
        }
        $DB =& Database::singleton();
        if(isset($this->identifier))
        {
            $DB->selectRow("SELECT 'x' FROM " . $this->__table . " WHERE CommentID=" . $DB->quote($this->identifier), &$exists);
            
            if($exists == array()) 
            {
                $insert_values = array_merge(array('CommentID' => $this->identifier), $values);
                $DB->insert($this->__table, $insert_values);
                $scoreVals = $this->score();
                $insert_values = array_merge($insert_values, $scoreVals);
                $DB->update('radiology_review', $insert_values, array('CommentID' => $this->identifier));
            }
            else
            {
                $DB->update($this->__table, $values, array('CommentID' => $this->identifier));
                $scoreVals = $this->score();
                $values = array_merge($values, $scoreVals);
                $DB->update('radiology_review', $values, array('CommentID' => $this->identifier));
            }

        }
        return true;
    }


}
?>


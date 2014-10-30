<?php
class NDB_BVL_Instrument_radiology_review extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

//    var $yesNo = array(NULL=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
  //  var $columnHeaders = array("certain_header", "uncertain_header", "left_header", "right_header");
    /**
    * sets up basic data, such as the HTML_Quickform object, and so on.
    *
    * @param string $commentID  the CommentID identifying the data to load
    * @param string $page       if a multipage form, the page to show
    * @return void
    * @access public
    */
    function setup($commentID, $page){
        $this->formType="XIN";
        $this->form = new HTML_Quickform('test_form');
        $this->page = $page;            // page label (number or
                                        // string - used by
                                        // user-defined child classes)

        // set the object properties
        $this->testName = "radiology_review";           // test_names.Test_name
        $this->table = 'radiology_review';             // name of table containing


        // data keyed by commentID
        $this->commentID = $commentID;

        $this->_requiredElements = array('T1_review');
        
        $this->dateTimeFields=array("Date_taken");
        
        // setup the form
        $this->_setupForm();

        $this->localDefaults = array_merge($this->localDefaults, array("certain_header"=>"Certain", "uncertain_header"=>"Uncertain", "right_header"=>"<b>Right</b>", "left_header"=>"<b>Left</b>"));
    }

    /**
    * method to build the HTML_Quickform object into a paged form
    *
    * @return void
    * @access private
    */
    function _setupForm(){

        //Defines the call back function for HTML Quickform to use when validating the form.
        $this->form->addFormRule(array(&$this,'XINValidate'));

        // display test name
        $this->form->addElement('header', 'instrument_title', "Radiology Review Form");
        $this->form->addElement('static', null, '</br>');

        // automatically adds examiner & date of administration
  //      $this->_addMetadataFields();

   /*     $yes_no_option= array(NULL=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
    	$normal_option= array(NULL=>"", "normal"=>"Normal","abnormal"=>"Abnormal", "atypical"=>"Atypical", "not_answered"=>"Not Answered");
    	$exclusionaryOrNot = array(NULL=>"", "exclusionary"=>"Exclusionary", "non_exclusionary"=>"Non-Exclusionary", "not_answered"=>"Not Answered");
        $BMBs = array("0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3", "4"=>"4", "5"=>"5", "6"=>"6", "7"=>"7", "8"=>"8", "9"=>"9", "10"=>"10", "11"=>"11", "12"=>"12", "13"=>"13", "14"=>"14", "15"=>"15", "16"=>"16", "17"=>"17", "18"=>"18", "19"=>"19", "20"=>"20", "not_answered"=>"Not Answered");
*/
       	//These date fields were first not added to $this->dateTimeFields so they weren't saving.
//      $this->form->addElement('date', 'MRI_date', 'Date of MRI acquisition');
//	    $this->form->addElement('date', 'Review_date', 'Date of local radiology review');
        $this->form->addElement('static', null, '</br>');
        $this->form->addElement('static', null, '</br>');
//o        $this->form->addElement("select", "T1_review", "How would you rate the T1 scan?", array(null=>"", "normal"=>"Normal", "atypical"=>"Atypical", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered"));
        $this->form->addElement("static", "T1_review", "Is there any incidental finding in the T1 scan?"); //, $this->yesNo);
        $this->form->addElement("static",  "T1_findings", $this->indent . "If yes, please describe:"); //, array("T1_review{@}=={@}yes"), "Required if 'Yes' above");
        $this->form->addElement("static", "FLAIR_review", "Is there any incidental finding in the FLAIR scan?"); //, $this->yesNo);
        $this->form->addElement("static",  "FLAIR_findings", $this->indent . "If yes, please describe:"); //, array("FLAIR_review{@}=={@}yes"), "Required if 'Yes' above");
        $this->form->addElement("static", "GRE_T2_star_review", "Is there any incidental finding in the GRE T2* scan?"); //, $this->yesNo);        
        $this->form->addElement("static",  "GRE_T2_star_findings", $this->indent . "If yes, please describe:"); //, array("GRE_T2_star_review{@}=={@}yes"), "Required if 'Yes' above");
        $this->form->addElement("static", "DTI64_review", "Is there any incidental finding in the 64-direction DTI scan?"); //, $this->yesNo);
        $this->form->addElement("static",  "DTI64_findings", $this->indent . "If yes, please describe:"); //, array("DTI64_review{@}=={@}yes"), "Required if 'Yes' above");
        $this->form->addElement("static", "general_comments", "General comments:");
        $this->form->addElement('static', null, '</br>');

        $this->form->addElement('header', null, 'Rotterdam Scan Study (RSS) Scale for White Matter Lesions (WML) Rating');
        $this->form->addElement('static', null, '</br>');
        $this->form->addElement('static', null, '<i>The following section pertains to the FLAIR</i>');
        $this->form->addElement('static', null, '</br>');
        $this->form->addElement("static", "fazekas_score", "FLAIR White Matter Fazekas score: ", $fazekas_score);
        $this->form->addElement('static', null, '</br>');
        $this->form->addElement("static", "any_WML", "Are there any WMLs?", $yes_no_option);
        $this->form->addElement('static', null, '</br>');

        $group[] =&$this->form->createElement("static", "right_header");
        $group[] =&$this->form->createElement("static", "left_header");
        $group[] =&$this->form->createElement("static", null, "</br>");
        $this->form->addGroup($group, "hemisphere_headers1", "", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement("static", null, "<b>Frontal subcortical white matter regions</b>");
        $group[] =&$this->form->createElement("static", "frontal_white_right_lt3", "", $BMBs);
        $group[] =&$this->form->createElement("static", "frontal_white_left_lt3", "", $BMBs);
        $this->form->addGroup($group, "frontal_white_lt3", $this->indent . "Number of WMLs <3mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "frontal_white_right_3_10", "", $BMBs);
        $group[] =&$this->form->createElement("static", "frontal_white_left_3_10", "", $BMBs);
        $this->form->addGroup($group, "frontal_white_3_10", $this->indent . "Number of WMLs <3-10mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "frontal_white_right_gt10", "", $BMBs);
        $group[] =&$this->form->createElement("static", "frontal_white_left_gt10", "", $BMBs);
        $this->form->addGroup($group, "frontal_white_gt10", $this->indent . "Number of WMLs >10mm", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement("static", null, "<b>Parietal subcortical white matter regions</b>");
        $group[] =&$this->form->createElement("static", "parietal_white_right_lt3", "", $BMBs);
        $group[] =&$this->form->createElement("static", "parietal_white_left_lt3", "", $BMBs);
        $this->form->addGroup($group, "parietal_white_lt3", $this->indent . "Number of WMLs <3mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "parietal_white_right_3_10", "", $BMBs);
        $group[] =&$this->form->createElement("static", "parietal_white_left_3_10", "", $BMBs);
        $this->form->addGroup($group, "parietal_white_3_10", $this->indent . "Number of WMLs <3-10mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "parietal_white_right_gt10", "", $BMBs);
        $group[] =&$this->form->createElement("static", "parietal_white_left_gt10", "", $BMBs);
        $this->form->addGroup($group, "parietal_white_gt10", $this->indent . "Number of WMLs >10mm", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement("static", null, "<b>Occipital subcortical white matter regions</b>");
        $group[] =&$this->form->createElement("static", "occipital_white_right_lt3", "", $BMBs);
        $group[] =&$this->form->createElement("static", "occipital_white_left_lt3", "", $BMBs);
        $this->form->addGroup($group, "occipital_white_lt3", $this->indent . "Number of WMLs <3mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "occipital_white_right_3_10", "", $BMBs);
        $group[] =&$this->form->createElement("static", "occipital_white_left_3_10", "", $BMBs);
        $this->form->addGroup($group, "occipital_white_3_10", $this->indent . "Number of WMLs <3-10mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "occipital_white_right_gt10", "", $BMBs);
        $group[] =&$this->form->createElement("static", "occipital_white_left_gt10", "", $BMBs);
        $this->form->addGroup($group, "occipital_white_gt10", $this->indent . "Number of WMLs >10mm", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement("static", null, "<b>Temporal subcortical white matter regions</b>");
        $group[] =&$this->form->createElement("static", "temporal_white_right_lt3", "", $BMBs);
        $group[] =&$this->form->createElement("static", "temporal_white_left_lt3", "", $BMBs);
        $this->form->addGroup($group, "temporal_white_lt3", $this->indent . "Number of WMLs <3mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "temporal_white_right_3_10", "", $BMBs);
        $group[] =&$this->form->createElement("static", "temporal_white_left_3_10", "", $BMBs);
        $this->form->addGroup($group, "temporal_white_3_10", $this->indent . "Number of WMLs <3-10mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "temporal_white_right_gt10", "", $BMBs);
        $group[] =&$this->form->createElement("static", "temporal_white_left_gt10", "", $BMBs);
        $this->form->addGroup($group, "temporal_white_gt10", $this->indent . "Number of WMLs >10mm", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement("static", null, "<b>Whole brain subcortical white matter regions</b>");
        $group[] =&$this->form->createElement("static", "whole_brain_white_right_lt3", "", $BMBs);
        $group[] =&$this->form->createElement("static", "whole_brain_white_left_lt3", "", $BMBs);
        $this->form->addGroup($group, "whole_brain_white_lt3", $this->indent . "Number of WMLs <3mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "whole_brain_white_right_3_10", "", $BMBs);
        $group[] =&$this->form->createElement("static", "whole_brain_white_left_3_10", "", $BMBs);
        $this->form->addGroup($group, "whole_brain_white_3_10", $this->indent . "Number of WMLs <3-10mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "whole_brain_white_right_gt10", "", $BMBs);
        $group[] =&$this->form->createElement("static", "whole_brain_white_left_gt10", "", $BMBs);
        $this->form->addGroup($group, "whole_brain_white_gt10", $this->indent . "Number of WMLs >10mm", $this->_GUIDelimiter, false);
        unset($group);

        //Scored fields
        //vascular laod = sum of all (s+m+l) white matter lesions per hemisphere
        $total_subcortical = array("<b>Total # of small lesions</b>"=>array('total_subcortical_small_lesions_right'=>$BMBs50, 'total_subcortical_small_lesions_left'=>$BMBs50),
                                    "<b>Total # of medium lesions</b>"=>array('total_subcortical_medium_lesions_right'=>$BMBs50, 'total_subcortical_medium_lesions_left'=>$BMBs50),
                                    "<b>Total # of large lesions</b>"=>array('total_subcortical_large_lesions_right'=>$BMBs50, 'total_subcortical_large_lesions_left'=>$BMBs50),
                                    "<b>Vascular load</b>"=>array('vascular_load_right'=>$BMBs50, 'vascular_load_left'=>$BMBs50),
                                    "<b>Total # of small lesions, whole brain</b>"=>array('total_subcortical_small_lesions_whole_brain'=>$BMBs50),
                                    "<b>Total # of medium lesions, whole brain</b>"=>array('total_subcortical_medium_lesions_whole_brain'=>$BMBs50),
                                    "<b>Total # of large lesions, whole brain</b>"=>array('total_subcortical_large_lesions_whole_brain'=>$BMBs50),
                                    "<b>Vascular load, whole brain</b>"=>array('vascular_load_whole_brain'=>$BMBs50)
       );

        $z=1;

        foreach ($total_subcortical as $label => $question) {
        //    $this->form->addElement("static", "total_subcortical_h$z", $label);
        //    $this->tpl_data["total_subcortical$z"] = $question;
            foreach ($question as $field=>$values) {
                $group[] =&$this->form->createElement("static", $field);
            }
            $this->form->addGroup($group, "",$this->indent . $label, $this->_GUIDelimiter, false);
            unset($group);
            $z++;
        }


        $this->form->addElement("static", null, "<b>Periventricular white matter regions</b>");
        $group[] =&$this->form->createElement("static", "periventricular_frontal_capping_right", "", $BMBs);
        $group[] =&$this->form->createElement("static", "periventricular_frontal_capping_left", "", $BMBs);
        $this->form->addGroup($group, "periventricular_frontal_capping", $this->indent . "Adjacent to lateral horn (frontal capping)", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "periventricular_bands_right", "", $BMBs);
        $group[] =&$this->form->createElement("static", "periventricular_bands_left", "", $BMBs);
        $this->form->addGroup($group, "periventricular_bands", $this->indent . "Adjacent to lateral wall of lateral ventricles (bands)", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "periventricular_occipital_capping_right", "", $BMBs);
        $group[] =&$this->form->createElement("static", "periventricular_occipital_capping_left", "", $BMBs);
        $this->form->addGroup($group, "periventricular_occipital_capping", $this->indent . "Adjacent to occipital horn (occiptal capping)", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "WM_periventricular_lesions_right", "", $BMBs);
        $group[] =&$this->form->createElement("static", "WM_periventricular_lesions_left", "", $BMBs);
        $this->form->addGroup($group, "periventricular_WM", $this->indent . "", $this->_GUIDelimiter, false);
        unset($group);
        $this->form->addElement('static', null, '</br>');

        //Scored fields
        $total_periventricular = array("<b>Total # of WM periventricular lesions</b>"=>array('total_periventricular_lesions_right'=>$BMBs50, 'total_periventricular_lesions_left'=>$BMBs50),
                                       "<b>Total # of WM periventricular lesions, whole brain</b>"=>array('total_periventricular_lesions_whole_brain'=>$BMBs50));
        $z=1;

        foreach ($total_periventricular as $label => $question) {
        //    $this->form->addElement("static", "total_periventricular_h$z", $label);
        //    $this->tpl_data["total_periventricular$z"] = $question;
            foreach ($question as $field=>$values) {
                $group[] =&$this->form->createElement("static", $field, $lal);
            }
            $this->form->addGroup($group, "",$this->indent . $label, $this->_GUIDelimiter, false);
            unset($group);
        $z++;
        }


/*
        $group[] =&$this->form->createElement("static", "whole_brain_white_right_3_10", "", $BMBs);
        $group[] =&$this->form->createElement("static", "whole_brain_white_left_3_10", "", $BMBs);
        $this->form->addGroup($group, "whole_brain_white_3_10", $this->indent . "Number of WMLs <3-10mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "whole_brain_white_right_gt10", "", $BMBs);
        $group[] =&$this->form->createElement("static", "whole_brain_white_left_gt10", "", $BMBs);
        $this->form->addGroup($group, "whole_brain_white_gt10", $this->indent . "Number of WMLs >10mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "cortex_right_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cortex_right_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cortex_right_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cortex_right_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cortex_right_5_10_certain", "", $BMBs);
        $this->form->addElement("static", null, "<b>Frontal subcortical white matter regions</b>");
        $group[] =&$this->form->createElement("static", "frontal_white_right_lt3", "", $BMBs);
        $group[] =&$this->form->createElement("static", "frontal_white_left_lt3", "", $BMBs);
        $this->form->addGroup($group, "frontal_white_lt3", $this->indent . "Number of WMLs <3mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("select", "frontal_white_right_3_10", "", $BMBs);
        $group[] =&$this->form->createElement("select", "frontal_white_left_3_10", "", $BMBs);
        $this->form->addGroup($group, "frontal_white_3_10", $this->indent . "Number of WMLs <3-10mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("select", "frontal_white_right_gt10", "", $BMBs);
        $group[] =&$this->form->createElement("select", "frontal_white_left_gt10", "", $BMBs);
        $this->form->addGroup($group, "frontal_white_gt10", $this->indent . "Number of WMLs >10mm", $this->_GUIDelimiter, false);
        unset($group);

        $group[] =&$this->form->createElement("select", "cortex_right_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("select", "cortex_right_5_10_certain", "", $BMBs);
        */

        $this->form->addElement('header', null, 'Brain Observer Micro Bleed Scale (BOMBS)');
        $this->form->addElement('static', null, '</br>');
        $this->form->addElement('static', null, '<i>The following section pertains to the GRE T2*</i>');
        $this->form->addElement('static', null, '</br>');

        $this->form->addElement("static", "any_BMBs", "Are there any BMBs?", $yes_no_option);
        $this->form->addElement("static", "1_2_BMBs", "Are there 1-2 BMBs?", $yes_no_option);
        $this->form->addElement("static", "uncertain_BMBs", "Uncertain about any BMBs?", $yes_no_option);
        $this->form->addElement('static', null, '</br>');

        $group[] =&$this->form->createElement("static", "right_header");
        $group[] =&$this->form->createElement("static", null, "</br>");
        $group[] =&$this->form->createElement("static", "left_header");
        $group[] =&$this->form->createElement("static", null, "</br>");
        $this->form->addGroup($group, "hemisphere_headers2", "", $this->_GUIDelimiter, false);
        unset($group);

        $group[] =&$this->form->createElement("static", "certain_header");
        $group[] =&$this->form->createElement("static", "uncertain_header");
        $group[] =&$this->form->createElement("static", "certain_header");
        $group[] =&$this->form->createElement("static", "uncertain_header");
        $this->form->addGroup($group, "certainty_headers", "", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement("static", null, "<b>Cortex/grey-white junction</b>");
        $group[] =&$this->form->createElement("static", "cortex_right_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cortex_right_lt5_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cortex_left_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cortex_left_lt5_uncertain", "", $BMBs);
        $this->form->addGroup($group, "cortex_lt5", $this->indent . "Number of BMBs <5mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "cortex_right_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cortex_right_5_10_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cortex_left_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cortex_left_5_10_uncertain", "", $BMBs);
        $this->form->addGroup($group, "cortex_5_10", $this->indent . "Number of BMBs 5-10mm", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement("static", null, "<b>Subcortical white matter</b>");
        $group[] =&$this->form->createElement("static", "subcortical_white_matter_right_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "subcortical_white_matter_right_lt5_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "subcortical_white_matter_left_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "subcortical_white_matter_left_lt5_uncertain", "", $BMBs);
        $this->form->addGroup($group, "subcortical_white_matter_lt5", $this->indent . "Number of BMBs <5mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "subcortical_white_matter_right_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "subcortical_white_matter_right_5_10_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "subcortical_white_matter_left_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "subcortical_white_matter_left_5_10_uncertain", "", $BMBs);
        $this->form->addGroup($group, "subcortical_white_matter_5_10", $this->indent . "Number of BMBs 5-10mm", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement("static", null, "<b>Basal ganglia grey matter</b>");
        $group[] =&$this->form->createElement("static", "basal_ganglia_grey_matter_right_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "basal_ganglia_grey_matter_right_lt5_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "basal_ganglia_grey_matter_left_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "basal_ganglia_grey_matter_left_lt5_uncertain", "", $BMBs);
        $this->form->addGroup($group, "basal_ganglia_grey_matter_lt5", $this->indent . "Number of BMBs <5mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "basal_ganglia_grey_matter_right_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "basal_ganglia_grey_matter_right_5_10_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "basal_ganglia_grey_matter_left_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "basal_ganglia_grey_matter_left_5_10_uncertain", "", $BMBs);
        $this->form->addGroup($group, "basal_ganglia_grey_matter_5_10", $this->indent . "Number of BMBs 5-10mm", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement("static", null, "<b>Internal and external capsule</b>");
        $group[] =&$this->form->createElement("static", "internal_external_capsule_right_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "internal_external_capsule_right_lt5_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "internal_external_capsule_left_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "internal_external_capsule_left_lt5_uncertain", "", $BMBs);
        $this->form->addGroup($group, "internal_external_capsule_lt5", $this->indent . "Number of BMBs <5mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "internal_external_capsule_right_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "internal_external_capsule_right_5_10_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "internal_external_capsule_left_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "internal_external_capsule_left_5_10_uncertain", "", $BMBs);
        $this->form->addGroup($group, "internal_external_capsule_5_10", $this->indent . "Number of BMBs 5-10mm", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement("static", null, "<b>Thalamus</b>");
        $group[] =&$this->form->createElement("static", "thalamus_right_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "thalamus_right_lt5_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "thalamus_left_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "thalamus_left_lt5_uncertain", "", $BMBs);
        $this->form->addGroup($group, "thalamus_lt5", $this->indent . "Number of BMBs <5mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "thalamus_right_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "thalamus_right_5_10_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "thalamus_left_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "thalamus_left_5_10_uncertain", "", $BMBs);
        $this->form->addGroup($group, "thalamus_5_10", $this->indent . "Number of BMBs 5-10mm", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement("static", null, "<b>Brainstem</b>");
        $group[] =&$this->form->createElement("static", "brainstem_right_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "brainstem_right_lt5_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "brainstem_left_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "brainstem_left_lt5_uncertain", "", $BMBs);
        $this->form->addGroup($group, "brainstem_lt5", $this->indent . "Number of BMBs <5mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "brainstem_right_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "brainstem_right_5_10_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "brainstem_left_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "brainstem_left_5_10_uncertain", "", $BMBs);
        $this->form->addGroup($group, "brainstem_5_10", $this->indent . "Number of BMBs 5-10mm", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement("static", null, "<b>Cerebellum</b>");
        $group[] =&$this->form->createElement("static", "cerebellum_right_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cerebellum_right_lt5_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cerebellum_left_lt5_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cerebellum_left_lt5_uncertain", "", $BMBs);
        $this->form->addGroup($group, "cerebellum_lt5", $this->indent . "Number of BMBs <5mm", $this->_GUIDelimiter, false);
        unset($group);
        $group[] =&$this->form->createElement("static", "cerebellum_right_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cerebellum_right_5_10_uncertain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cerebellum_left_5_10_certain", "", $BMBs);
        $group[] =&$this->form->createElement("static", "cerebellum_left_5_10_uncertain", "", $BMBs);
        $this->form->addGroup($group, "cerebellum_5_10", $this->indent . "Number of BMBs 5-10mm", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement('static', null, '</br>');

        //Scored fields
        $total_microbleeds = array("<b>Total # of microbleeds</b>"=>array("total_microbleeds_right_certain"=>$BMBs, "total_microbleeds_right_uncertain"=>$BMBs, "total_microbleeds_left_certain"=>$BMBs, "total_microbleeds_left_uncertain"=>$BMBs),
                            "<b>Global microbleeds (R+L Certain)</b>"=>array("total_microbleeds_whole_brain_certain"=>$BMBs),
                            "<b>Global microbleeds (R+L Uncertain)</b>"=>array("total_microbleeds_whole_brain_uncertain"=>$BMBs));

        $z=1;
        foreach ($total_microbleeds as $label => $question) {
        //    $this->form->addElement("static", "total_microbleeds_h$z", $label);
        //    $this->tpl_data["total_microbleeds$z"]= $question;
            foreach ($question as $field=>$values){
                $group[] =&$this->form->createElement("static", $field, "");
            }
            $this->form->addGroup($group, "", $this->indent . $label, $this->_GUIDelimiter, false);
            unset($group);
            $z++;
        }

        $this->form->addElement('static', null, '</br>');

        $this->form->addElement('static', 'findings_exclusionary', "If there are incidental findings, are they exclusionary?", $exclusionaryOrNot);
//        $this->XINRegisterRule('exculsionary', array('review_results{@}=={@}abnormal|atypical'), "Please indicate if the Abnormal or Atypical review is Exclusionary or Not."); 
        $this->form->addElement('static', null, '</br>');
        $this->form->addElement('static', null, '</br>');
        
//        $this->form->addElement('select', 'review_results', 'Results of local radiology review?', $normal_option);
//       	$this->form->addElement('static', null, $this->indent . $this->indent . 'If Abnormal or Atypical, describe incidental finding(s)'); 
 //       $this->addTextAreaElement('incidental_findings', 'Description of incidental findings:');
 //       $this->form->addElement('static', null, '</br>');
  //      $this->addTextAreaElement('Incidental_findings', $this->indent . $this->indent . 'Description of incidental findings:', array("Review_results{@}=={@}abnormal"), "Please describe the abnormality");
    } // End Setup form

/**
    * adds metadata fields (such as Examiner and Date_taken) to the
    * current form
    *
    * @return void
    * @access private
    */
    function _addMetadataFields()
    {
        $config =& NDB_Config::singleton();
        $this->dateOptions = array(
        'language' => 'en',
        'format'   => 'YMd',
        'minYear'  => $config->getSetting('startYear'),
        'maxYear'  => $config->getSetting('endYear'),
        'addEmptyOption' => true,
        'emptyOptionValue' => null
        );

        $this->form->addElement('date', 'Date_taken', 'Date of Administration', $this->dateOptions);

        $examiners = $this->_getExaminerNames();
        $this->form->addElement('select', 'Examiner', 'Rater', $examiners);

     	$this->form->addGroupRule('Date_taken', 'Date of Administration is required', 'required');

        $this->form->registerRule('checkdate', 'callback', '_checkDate');
        $this->form->addRule('Date_taken', 'Date of Administration is invalid', 'checkdate');

        $this->form->addRule('Examiner', 'Examiner is required', 'required');
    }
}
?>

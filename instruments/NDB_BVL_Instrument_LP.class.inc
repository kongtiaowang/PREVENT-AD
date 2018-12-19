<?php

class NDB_BVL_Instrument_LP extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

    var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");

    /*
       INSERT INTO test_names VALUES ('', 'LP', 'LP Data Form', '0', '1', NULL);

       INSERT INTO instrument_subtests VALUES('', 'LP', 'LP_page1', 'LP Data Form', 1);

       INSERT INTO test_battery VALUES ('', 'LP', '15000', '33000', 'Y', 'Visit', '1');

     */

    /**
     * Array of column names to be ignored by the double data entry conflict detector.
     */
    /**
     * sets up basic data, such as the HTML_Quickform object, and so on.
     *
     * @param string $commentID  the CommentID identifying the data to load
     * @param string $page       if a multipage form, the page to show
     * @return void
     * @access public
     */

    function setup($commentID = NULL, $page = NULL){
        $this->formType="XIN";
        $this->form = new LorisForm('test_form');
        $this->page = $page;            // page LPel (number or
        // string - used by
        // user-defined child classes)

        // set the object properties
        $this->testName = "LP";           // test_names.Test_name
        $this->table = 'LP';              // name of database table corresponding to instrument
        // data keyed by commentID
        $this->commentID = $commentID;

        //The array of dates/timestamps to convert to database dates/timestamps
        //Any HTML_Quickform date elements must be listed here
        $this->dateTimeFields=array("Date_taken", "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "LP_start_time", "CSF_time_frozen");

        //The array of selects with multiple answers allowed
        //Any HTML_Quickform multiple selects must be listed here
        $this->_selectMultipleElements = array();

        // required fields for data entry completion status
        $this->_requiredElements = array('Examiner', 'platelets', 'post_LP_headache');
        $this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate'); 

        $this->localDefaults = array_merge($this->localDefaults, array("diagnosis_header"=>"Diagnosis", "current_past_header"=>"Current/Past", "date_header"=>"Date", "procedure_header"=>"Type of surgical procedure", "new_change_header"=>"New or change of medication", "test_done_header"=>"Test done", "test_result_header"=>"Result", "units_header"=>"Units", "normal_range_header"=>"Normal Range"));

        $config =& NDB_Config::singleton();
        $this->dateOptions = array(
                'language' => 'en',
                'format'   => 'YMd',
                'minYear'  => $config->getSetting('startYear'),
                'maxYear'  => $config->getSetting('endYear'),
                'addEmptyOption' => true,
                'emptyOptionValue' => null
                );

        // setup the form
        $this->_setupForm();

    }

    /**
     * method to build the HTML_Quickform object into a paged form
     *
     * @return void
     * @access private
     */
    function _setupForm(){
        if(preg_match("/LP(_page[0-9]+)/",$this->page,$matches)){
            call_user_func(array($this, $matches[1]));
        } else {
            $this->_main();
        }

        //Defines the call back function for HTML Quickform to use when validating the form.
        $this->form->addFormRule(array(&$this,'XINValidate'));
    }

    /**
     * generates the main page of the form.
     *
     * @return void
     * @access private
     *
     */
    function _main(){
        // display test name
        $this->form->addElement('header', 'instrument_title', "LP Data Form");
        $this->form->addElement("static", null, "</br>");


        // automatically adds examiner & date of administration
        $this->_addMetadataFields();
        $this->form->addElement("static", null, "</br>");
    }

    function _page1(){

        $this->form->addElement("header", null, "LP Data Form");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("header", null, "Medical Update");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "<b>Inclusion/Exclusion Criteria for LP</b>");

        $incl_excl = array("platelets"=>"Are the subject's platelets at least 100,000?", "nicotine_drugs"=>"Has the subject used nicotine-containing products in the past 48 hours or recreational drugs within the past 2 weeks?", "new_medications_dosages"=>"Has the subject taken any new medications or changed the dosages of allowed medications since the screening visit? If so, are these medications exclusionary for LP?", "illnesses_surgeries_accidents"=>"Has the subject had any illnesses, surgeries, accidents, or change or medication since he/she was last seen? If so, is this exclusionary for the LP? Describe on next page.", "proceed"=>"Is it OK to proceed with the study?");
        $db =& Database::singleton();
        $visit_label = $db->pselectOne("select visit_label from session where ID =:sid", array("sid"=>$this->getSessionID()));
        if (strpos($visit_label, 'POICA') !== false ) {
            $incl_excl['platelets'] = "Are the subject's platelets at least 100 10^9/L?";
            $incl_excl['new_medications_dosages'] = "Has the subject taken any new medications or changed the dosages of allow medications since the last (be sure to ask about cold, headache, and natural remedies)? If so, are these medications exclusionary for LP? List all meds on next page.";
            $incl_excl['illnesses_surgeries_accidents'] = "Has the subject had any illnesses, surgeries, or accidents since the last visit?";
        }

        foreach ($incl_excl as $field=>$value)
        {
            $this->form->addElement('select', $field, $value, $this->yesNo);
        }

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "<b>Vital Signs</b>");
        $this->addTextAreaElement("bp_sitting", "BP Sitting:");
        $this->addTextAreaElement("pulse_sitting", "Pulse Sitting:");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("static", null, "<b>LP CSF Collection</b>");
        $this->form->addElement("select", "position", "Patient position:", array(null=>'', 'sitting'=>'Sitting', 'lateral_decubitus'=>'Lateral decubitus', 'not_answered'=>'Not Answered')); 
        if (strpos($visit_label, 'POICA') !== false ) {
            $this->addHourMinElement('LP_start_time', 'LP Start Time ____ H ____ (time of Xyloicain injection)');
        } else {
            $this->addHourMinElement('LP_start_time', 'LP Start Time (24hr):');
        }
        $this->addTextElement('CSF_obtained', 'Total CSF obtained (mLs):');
        $this->addHourMinElement('CSF_time_frozen', 'Time CSF frozen (24hr):');
        $this->addTextElement('minutes_lying_post_LP', 'Minutes lying down post-LP:');
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("static", null, "<b>CSF Lab data</b>");
        //$this->form->addElement("select", "fluid", "Fluid Appearance", array("clear"=>"Clear", "other"=>"Other", "not_answered"=>"Not Answered")); 
        //$this->form->addElement("header", null, "<b>CBC:</b>");
        //$this->addTextElement("select", "rbc", "RBCs", array("clear"=>"Clear", "other"=>"Other", "not_answered"=>"Not Answered")); 

        $questions = array("1_fluid"=>"1. Fluid Appearance", "2_rbc"=>"2. RBCs", "3_neutrophils"=>"3. Neutrophils", "4_lymphocytes"=>"4. Lymphocytes", "5_mononuclears"=>"5. Mononuclears", "6_epithelial_cells"=>"6. Epithelial cells", "7_other_cells"=>"7. Other cells", "aspect_fl"=>"Aspect (FL)", "nucleated_cells_fl"=>"Nucleated cells (FL)", "erythrocytes_fl"=>"Erythrocytes (FL)", "lymphocytes_fl"=>"Lymphocytes (FL)", "neutrophiles_fl"=>"Neutrophiles (FL)", "other_cells_fl"=>"Other cells (FL)", "8_wbc"=>"8. Total WBCs", "9_glucose"=>"9. Glucose", "10_micro_protein"=>"10. Micro total protein", "11_other"=>"11. Other 1", "12_other"=>"12. Other 2", "13_other"=>"13. Other 3");

        $group[] =&$this->form->createElement("static", "", null);
        $group[] =&$this->form->createElement("static", "test_done_header", null);
        $group[] =&$this->form->createElement("static", "test_result_header", null);
        $group[] =&$this->form->createElement("static", "units_header", null);
        $group[] =&$this->form->createElement("static", "normal_range_header", null);
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);

        foreach ($questions as $field=>$value)
        {
            if ($field == "1_fluid" || $field == "aspect_fl") {
                $group[] =&$this->form->createElement("static", "", null);
                $group[] =&$this->form->createElement("select", "{$field}_done", "", $this->yesNo);
                $group[] =&$this->form->createElement("select", "{$field}_result", "", array(null=>'', "clear"=>"Clear", "other"=>"Other", "not_answered"=>"Not Answered"));
                $group[] =&$this->form->createElement("static", null, '');
                $group[] =&$this->form->createElement("static", null, '');
                $group[] =&$this->form->createElement("static", null, '');
                $this->form->addGroup($group, "{$field}_gr", $value, $this->_GUIDelimiter, false);
                unset($group);
                $this->XINRegisterRule("{$field}_done", array("{$field}_done{@}=={@}"), "Required", "{$field}_gr");
                $this->XINRegisterRule("{$field}_result", array("{$field}_done{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
                if (strpos($visit_label, 'POICA') !== false ) {
                    $this->XINRegisterRule("{$field}_done", array("{$field}_done{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("{$field}_result", array("{$field}_result{@}=={@}NEVER_REQUIRED"));
                }
            }

            elseif ($field == "9_glucose" || $field == "10_micro_protein") {
                $group[] =&$this->form->createElement("static", "", null);
                $group[] =&$this->form->createElement("select", "{$field}_done", "", $this->yesNo);
                $group[] =&$this->form->createElement("text", "{$field}_result");
                $group[] =&$this->form->createElement("static", "{$field}_result_units", "");
                $group[] =&$this->form->createElement("static", "{$field}_normal_range", "");
                $this->form->addGroup($group, "{$field}_gr", $value, $this->_GUIDelimiter, false);
                unset($group);
                $this->XINRegisterRule("{$field}_done", array("{$field}_done{@}=={@}"), "Required", "{$field}_gr");
                $this->XINRegisterRule("{$field}_result", array("{$field}_done{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
                if (strpos($visit_label, 'POICA') !== false ) {
                    $this->XINRegisterRule("{$field}_done", array("{$field}_done{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("{$field}_result", array("{$field}_result{@}=={@}NEVER_REQUIRED"));
                }
            }

            elseif (preg_match("/\_other$/", $field)) {
                $group[] =&$this->form->createElement("static", "", null);
                $group[] =&$this->form->createElement("text", "{$field}_done");
                $group[] =&$this->form->createElement("text", "{$field}_result");
                $group[] =&$this->form->createElement("text", "{$field}_result_units");
                $group[] =&$this->form->createElement("text", "{$field}_normal_range");
                $this->form->addGroup($group, "{$field}_gr", $value, $this->_GUIDelimiter, false);
                unset($group);
                $this->XINRegisterRule("{$field}_done", array("{$field}_done{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                $this->XINRegisterRule("{$field}_result", array("{$field}_done{@}!={@}"), "Result is required if test was done", "{$field}_gr");
                $this->XINRegisterRule("{$field}_result_units", array("{$field}_result_units{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                $this->XINRegisterRule("{$field}_normal_range", array("{$field}_normal_range{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
            }
            
            else {
                $results = array_combine(range(0, 50), range(0, 50));
                $results = array(null=>'') + $results + array("not_answered"=>"Not Answered");

                $group[] =&$this->form->createElement("static", "", null);
                $group[] =&$this->form->createElement("select", "{$field}_done", "", $this->yesNo);

                if ($field != '2_rbc' && $field != 'erythrocytes_fl')
                    $group[] =&$this->form->createElement("select", "{$field}_result", "", $results);
                else
                    $group[] =&$this->form->createElement("text", "{$field}_result", "");

                $group[] =&$this->form->createElement("static", "{$field}_result_units", "");
                $group[] =&$this->form->createElement("static", null, "");
                $this->form->addGroup($group, "{$field}_gr", $value, $this->_GUIDelimiter, false);
                unset($group);
                $this->XINRegisterRule("{$field}_done", array("{$field}_done{@}=={@}"), "Required", "{$field}_gr");
                $this->XINRegisterRule("{$field}_result", array("{$field}_done{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
                if (strpos($visit_label, 'POICA') !== false ) {
                    $this->XINRegisterRule("{$field}_done", array("{$field}_done{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("{$field}_result", array("{$field}_result{@}=={@}NEVER_REQUIRED"));
                }
            }
        }

        $this->form->addElement("static", null, "</br>");


        $this->form->addElement('static', null, '<b>Oligoclonal band</b>');

       $questions_oligoclonal = array("oligoclonal_albumin_csf"=>"Albumin – CSF", "oligoclonal_igg_csf"=>"IgG – CSF", "oligoclonal_albumin_serum"=>"Albumin – Serum", "oligoclonal_igg_serum"=>"IgG – Serum", "oligoclonal_index"=>"Index");

        $group[] =&$this->form->createElement("static", "", null);
        $group[] =&$this->form->createElement("static", "test_done_header", null);
        $group[] =&$this->form->createElement("static", "test_result_header", null);
        $group[] =&$this->form->createElement("static", "units_header", null);
        $group[] =&$this->form->createElement("static", "normal_range_header", null);
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);

        foreach ($questions_oligoclonal as $field=>$value) {

                $group[] =&$this->form->createElement("static", "", null);
                $group[] =&$this->form->createElement("select", "{$field}_done", "", $this->yesNo);
                $group[] =&$this->form->createElement("text", "{$field}_result");
                $group[] =&$this->form->createElement("static", "{$field}_result_units", "");
                $group[] =&$this->form->createElement("static", "{$field}_normal_range", "");
                $this->form->addGroup($group, "{$field}_gr", $value, $this->_GUIDelimiter, false);
                unset($group);
                $this->XINRegisterRule("{$field}_done", array("{$field}_done{@}=={@}"), "Required", "{$field}_gr");
                $this->XINRegisterRule("{$field}_result", array("{$field}_done{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
                if (strpos($visit_label, 'POICA') !== false ) {
                    $this->XINRegisterRule("{$field}_done", array("{$field}_done{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("{$field}_result", array("{$field}_result{@}=={@}NEVER_REQUIRED"));
                }
        }

        $this->form->addElement('static', null, '<b>Blood lab data</b>');

       $questions_blood_lab = array("blood_lab_glucose_fasting"=>"Glucose fasting", "blood_lab_other_1"=>"Other", "blood_lab_other_2"=>"Other", "blood_lab_other_3"=>"Other");

        $group[] =&$this->form->createElement("static", "", null);
        $group[] =&$this->form->createElement("static", "test_done_header", null);
        $group[] =&$this->form->createElement("static", "test_result_header", null);
        $group[] =&$this->form->createElement("static", "units_header", null);
        $group[] =&$this->form->createElement("static", "normal_range_header", null);
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);

        foreach ($questions_blood_lab as $field=>$value) {

            if (preg_match("/\_other_/", $field)) {
                $group[] =&$this->form->createElement("static", "", null);
                $group[] =&$this->form->createElement("text", "{$field}_done");
                $group[] =&$this->form->createElement("text", "{$field}_result");
                $group[] =&$this->form->createElement("text", "{$field}_result_units");
                $group[] =&$this->form->createElement("text", "{$field}_normal_range");
                $this->form->addGroup($group, "{$field}_gr", $value, $this->_GUIDelimiter, false);
                unset($group);
                $this->XINRegisterRule("{$field}_done", array("{$field}_done{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                $this->XINRegisterRule("{$field}_result", array("{$field}_done{@}!={@}"), "All fields are required if test was done", "{$field}_gr");
                $this->XINRegisterRule("{$field}_result_units", array("{$field}_result_units{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                $this->XINRegisterRule("{$field}_normal_range", array("{$field}_done{@}!={@}"), "All fields are required if test was done", "{$field}_gr");
            } else {
                $group[] =&$this->form->createElement("static", "", null);
                $group[] =&$this->form->createElement("select", "{$field}_done", "", $this->yesNo);
                $group[] =&$this->form->createElement("text", "{$field}_result");
                $group[] =&$this->form->createElement("static", "{$field}_result_units", "");
                $group[] =&$this->form->createElement("static", "{$field}_normal_range", "");
                $this->form->addGroup($group, "{$field}_gr", $value, $this->_GUIDelimiter, false);
                unset($group);
                $this->XINRegisterRule("{$field}_done", array("{$field}_done{@}=={@}"), "Required", "{$field}_gr");
                $this->XINRegisterRule("{$field}_result", array("{$field}_done{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
            }

        }


        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, '<b>CSF Biomarkers (please skip data entry for this section)</b>');
        $this->form->addElement("static", "ELISA_tau", "ELISA tau");
        $this->form->addElement("static", "ELISA_b_amyloid", "ELISA b amyloid");
        $this->form->addElement("static", "ELISA_final_b_amyloid1_42", "ELISA final b amyloid1-42");
        $this->form->addElement("static", "ELISA_amyloid_final_date", "ELISA amyloid final date");
        $this->form->addElement("static", "ELISA_ptau", "ELISA ptau");
        $this->form->addElement("static", "ELISA_date", "ELISA date");
        $this->form->addElement("static", "ELISA_NFL", "ELISA NFL");
        $this->form->addElement("static", "6plex_ApoAI", "6plex ApoAI");
        $this->form->addElement("static", "6plex_ApoAII", "6plex ApoAII");
        $this->form->addElement("static", "6plex_ApoB", "6plex ApoB");
        $this->form->addElement("static", "6plex_ApoCII", "6plex ApoCII");
        $this->form->addElement("static", "6plex_ApoCIII", "6plex ApoCIII");
        $this->form->addElement("static", "6plex_ApoE", "6plex ApoE");
        $this->form->addElement("static", "6plex_date", "6plex date");
        $this->form->addElement("static", "EGF", "EGF");
        $this->form->addElement("static", "Eotaxin", "Eotaxin");
        $this->form->addElement("static", "G_CSF", "G_CSF");
        $this->form->addElement("static", "GM_CSF", "GM_CSF");
        $this->form->addElement("static", "IFN_alpha_2", "IFN_alpha_2");
        $this->form->addElement("static", "IFNy", "IFNy");
        $this->form->addElement("static", "IL_10", "IL_10");
        $this->form->addElement("static", "IL_12P40", "IL_12P40");
        $this->form->addElement("static", "IL_12P70", "IL_12P70");
        $this->form->addElement("static", "IL_13", "IL_13");
        $this->form->addElement("static", "IL_15", "IL_15");
        $this->form->addElement("static", "IL_17", "IL_17");
        $this->form->addElement("static", "IL_1RA", "IL_1RA");
        $this->form->addElement("static", "IL_1alpha", "IL_1alpha");
        $this->form->addElement("static", "IL_1beta", "IL_1beta");
        $this->form->addElement("static", "IL_2", "IL_2");
        $this->form->addElement("static", "IL_3", "IL_3");
        $this->form->addElement("static", "IL_4", "IL_4");
        $this->form->addElement("static", "IL_5", "IL_5");
        $this->form->addElement("static", "IL_6", "IL_6");
        $this->form->addElement("static", "IL_7", "IL_7");
        $this->form->addElement("static", "IL_8", "IL_8");
        $this->form->addElement("static", "IP_10", "IP_10");
        $this->form->addElement("static", "MCP_1", "MCP_1");
        $this->form->addElement("static", "MIP_1alpha", "MIP_1alpha");
        $this->form->addElement("static", "MIP_1beta", "MIP_1beta");
        $this->form->addElement("static", "TNF_alpha", "TNF_alpha");
        $this->form->addElement("static", "TNF_beta", "TNF_beta");
        $this->form->addElement("static", "VEGF", "VEGF");
        $this->form->addElement("static", "29_plex_date", "29_plex_date");
        $this->form->addElement("static", "Abeta34", "Abeta34");
        $this->form->addElement("static", "Abeta34_date", "Abeta34_date");
        $this->form->addElement("static", "Abeta40", "Abeta40");
        $this->form->addElement("static", "synuclein", "synuclein");
        $this->form->addElement("static", "date_synuclein", "date_synuclein");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");

    }

    function _page2(){

        $this->form->addElement('header', null, 'Illness, accident, surgical procedures or medication changes:');
        $this->form->addElement("static", null, "</br>");

        // setup the form
        $procedures = array('a'=>'a.', 'b'=>'b.', 'c'=>'c.', 'd'=>'d.', 'e'=>'e.', 'f'=>'f.', 'g'=>'g.', 'h'=>'h.', 'i'=>'i.', 'j'=>'j.', 'k'=>'k.', 'l'=>'l.', 'm'=>'m.', 'n'=>'n.', 'o'=>'o.', 'p'=>'p.');

        foreach ($procedures as $p=>$q)
        {
            if ($p < 'e'){

                $this->addTextAreaElement("{$p}_diagnosis", "$q Diagnosis") ;
                $this->form->addElement("select", "{$p}_current_past", $this->indent . "Current/Past", array(null=>"", "current"=>"Current", "past"=>"Past", "not_answered"=>"Not Answered"));
                $this->addDateElement("{$p}", $this->indent . "Date", $this->dateOptions);
                $this->XINRegisterRule("{$p}_diagnosis", array("{$p}_diagnosis{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("{$p}_current_past", array("{$p}_diagnosis{@}!={@}"), "All fields are required if diagnosis was specified");
                $this->XINRegisterRule("{$p}_date", array("{$p}_diagnosis{@}!={@}", "{$p}_date_status{@}=={@}"), "Date required if diagnosis was specified", "{$p}_date_group");
                $this->XINRegisterRule("{$p}_date_status", array("{$p}_diagnosis{@}!={@}", "{$p}_date{@}=={@}"), "Date required if diagnosis was specified", "{$p}_date_group");
            }
        }

        foreach ($procedures as $p=>$q)
        {
            if ($p < 'g' && $p > 'd'){
                $this->addTextAreaElement("{$p}_procedure", "$q  Type of surgical procedure");
                $this->addDateElement("{$p}", $this->indent . "Date", $this->dateOptions);
                $this->XINRegisterRule("{$p}_procedure", array("{$p}_procedure{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("{$p}_date", array("{$p}_procedure{@}!={@}", "{$p}_date_status{@}=={@}"), "Date required if procedure specified", "{$p}_date_group");
                $this->XINRegisterRule("{$p}_date_status", array("{$p}_procedure{@}!={@}", "{$p}_date{@}=={@}"), "Date required if procedure specified", "{$p}_date_group");
            }         
        }

        foreach ($procedures as $p=>$q)
        {
            if ($p > 'f') {
                $this->addTextAreaElement("{$p}_new_change_med", "$q New or change in medication");
                $this->addDateElement("{$p}", $this->indent . "Date", $this->dateOptions);
                $this->XINRegisterRule("{$p}_new_change_med", array("{$p}_new_change_med{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("{$p}_date", array("{$p}_new_change_med{@}!={@}", "{$p}_date_status{@}=={@}"), "Date required if medication specified", "{$p}_date_group");
                $this->XINRegisterRule("{$p}_date_status", array("{$p}_new_change_med{@}!={@}", "{$p}_date{@}=={@}"), "Date required if medication specified", "{$p}_date_group");
            }

        }

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('header', null, 'Follow-up to LP:');
        $this->form->addElement("static", null, "</br>");
        $follow_up = array("post_LP_headache"=>"Did the subject have a post-LP headache?", "headache_relief"=>"If participant experienced a headache, was it relieved by lying down?", "nausea_vomiting"=>"Did the subject have nausea or vomiting?", "redness_LP_site"=>"Was there any redness at the LP site?", "pain_LP_site"=>"Was there any pain at the LP site?", "swelling_LP_site"=>"Was there any swelling at the LP site?", "drainage_LP_site"=>"Was there any drainage at the LP site?", "unusual_symptoms_LP"=>"Are there any new or unusual symptoms since the LP was performed? If yes, please list these as adverse events.");

        foreach ($follow_up as $field=>$value) {
            $this->form->addElement('select', $field, $value, $this->yesNo);
        }

        $this->XINRegisterRule("headache_relief", array("post_LP_headache{@}=={@}yes"), 'Required if experienced a headache'); 
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");

        $url = "main.php?test_name=".$this->testName."&candID=".$_REQUEST['candID']."&sessionID=".$sessionid."&commentID=".$commentid."&subtest=".$_REQUEST['subtest'];

    }

    function nextPage()
    {
        $db =& Database::singleton();
        $record = $db->pselect("SELECT subtest_name from instrument_subtests where test_name like '%$this->testName%'", array());
        $thisPage = substr($_REQUEST['subtest'], -1);
        $nextPage = $thisPage + 1;
        $size = sizeof($record);

        if ($thisPage < $size)
        {
            $url = "main.php?test_name=".$this->testName."&candID=".$_REQUEST['candID']."&sessionID=".$_REQUEST['sessionID']."&commentID=".$this->commentID."&subtest=".$this->testName."_page".$nextPage;
            $this->form->addElement("link", null, "", $url, $this->indent . $this->indent . $this->indent . $this->indent .$this->indent .$this->indent .$this->indent . "Next Page (is this page saved?)");
        }
    }

}
?>

<?php
require_once('RequiredIf.inc');

class NDB_BVL_Instrument_lab extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

    var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered", "not_applicable"=>"Not Applicable");
    var $lowHigh = array(null=>"", "low"=>"Low", "high"=>"High", "panic"=>"Panic", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered");

    var $scoreLabels = array(//"lab_source", 
                            "1_hb_result_units", /*"1_hb_normal_range",*/
                            "2_ht_result_units", /*"2_ht_normal_range",*/
                            "3_wbc_result_units", "3_wbc_normal_range",
                            "4_rbc_result_units", /*"4_rbc_normal_range",*/
                            "5_platelet_result_units", "5_platelet_normal_range",
                            "6_sodium_result_units", "6_sodium_normal_range",
                            "7_potassium_result_units", "7_potassium_normal_range",
                            "8_chloride_result_units", "8_chloride_normal_range",
                            "9_urea_result_units", "9_urea_normal_range",
                            "10_creatinine_result_units", "10_creatinine_normal_range",
                            "11_protein_tot_result_units", "11_protein_tot_normal_range",
                            "12_bilirubin_tot_result_units", "12_bilirubin_tot_normal_range",
                            "13_alk_phosph_result_units", "13_alk_phosph_normal_range",
                            "14_alt_result_units", "14_alt_normal_range",
                            "15_ast_result_units", "15_ast_normal_range",
                            "16_albumin_result_units", "16_albumin_normal_range",
                            "17_ggt_result_units", "17_ggt_normal_range",
                            "18_hba1c_result_units", "18_hba1c_normal_range",
                            "19_tsh_result_units", "19_tsh_normal_range",
                            "19_5_b12_result_units", "19_5_b12_normal_range",
                            "20_pt_result_units", "20_pt_normal_range",
                            "21_inr_result_units", "21_inr_normal_range",
                            "22_ptt_result_units", "22_ptt_normal_range",
                            "magnesium_result_units", "magnesium_normal_range",
                            "creatine_kinase_result_units", "creatine_kinase_normal_range",
                            "uric_acid_result_units", "uric_acid_normal_range",
                            "free_t4_result_units", "free_t4_normal_range",
                            "free_t3_result_units", "free_t3_normal_range",
                            );

	/*
	INSERT INTO test_names VALUES ('', 'lab', 'Lab Visit', '0', '1', NULL);

	INSERT INTO instrument_subtests VALUES('', 'lab', 'lab_page1', 'Enrollment Visit', 1);

	INSERT INTO test_battery VALUES ('', 'lab', '15000', '33000', 'Y', 'Visit', '1');
	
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

	function setup($commentID, $page){
		$this->formType="XIN";
		$this->form = new HTML_Quickform('test_form');
		$this->page = $page;            // page label (number or
		// string - used by
		// user-defined child classes)

		// set the object properties
		$this->testName = "lab";           // test_names.Test_name
		$this->table = 'lab';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_hb');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate'); 
		
         $this->localDefaults = array_merge($this->localDefaults, array("test_done_header"=>"Test done", "test_result_header"=>"Result", "units_header"=>"Units", "normal_range_header"=>"Normal Range"));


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
		if(ereg("lab(_page[0-9]+)",$this->page,$matches)){
			call_user_method($matches[1], &$this);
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
		$this->form->addElement('header', 'instrument_title', "Lab Visit");
        $this->form->addElement("static", null, "</br>");


		// automatically adds examiner & date of administration
		$this->_addMetadataFields();
        $this->form->addElement("static", null, "</br>");


	}

	function _page1(){

    	$ages = array_combine(range(30, 110), range(30, 110));
    	$ages = array(null=>'') + $ages + array("not_answered"=>"Not Answered");

		$this->form->addElement("header", null, "Lab Visit");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "lab_source", "Was this lab done at the Stop-AD Centre or at an external laboratory?", array(null=>"", "stopad"=>"Stop-AD Centre", "external_lab"=>"External laboratory", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("lab_source", array("lab_source{@}=={@}NEVER_REQUIRED"));
        $this->form->addElement("static", null, "Note: Beware that by choosing 'Stop-AD Centre', the test result units and ranges will be automatically populated and therefore anything entered for those columns will be overridden. This however does not apply to the 'Normal Range' field for '1. HB', '2. HT', and '4. RBC', and additionally, the 'Other' tests at the bottom as it is not possible to know their default values beforehand.");

        $this->form->addElement("header", null, "<b>CBC:</b>");

        $questions_CBC = array("1_hb"=>"1. HB", "2_ht"=>"2. HT", "3_wbc"=>"3. WBC", "4_rbc"=>"4. RBC", "5_platelet"=>"5. Platelet");
        $questions_biochemistry = array("6_sodium"=>"6. Sodium", "7_potassium"=>"7. Potassium", "8_chloride"=>"8. Chloride", "9_urea"=>"9. Urea", "10_creatinine"=>"10. Creatinine", "11_protein_tot"=>"11. Protein total", "12_bilirubin_tot"=>"12. Bilirubine total", "13_alk_phosph"=>"13. Phosphatase Alkalin", "14_alt"=>"14. ALT", "15_ast"=>"15. AST", "16_albumin"=>"16. Albumin", "17_ggt"=>"17. GGT", "18_hba1c"=>"18. HBA1C", "19_tsh"=>"19. TSH", "19_5_b12"=>"19.5 B12", "20_pt"=>"20. PT", "21_inr"=>"21. INR", "22_ptt"=>"22. PTT", "magnesium"=>"Magnesium", "creatine_kinase"=>"Creatine Kinase", "uric_acid"=>"Uric Acid", "free_t4"=>"FREE T4", "free_t3"=>"FREE T3", "23_other"=>"23. Other", "24_other"=>"24. Other", "25_other"=>"25. Other", "26_other"=>"26. Other", "27_other"=>"27. Other", "28_other"=>"28. Other");

        $group[] =&$this->form->createElement("static", "", null);
        $group[] =&$this->form->createElement("static", "test_done_header", null);
        $group[] =&$this->form->createElement("static", "test_result_header", null);
        $group[] =&$this->form->createElement("static", "units_header", null);
        $group[] =&$this->form->createElement("static", "normal_range_header", null);
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);

        $db =& Database::singleton();
        $visit_label = $db->pselectOne("select visit_label from session where ID =:sid", array("sid"=>$this->getSessionID()));

        foreach ($questions_CBC as $field=>$value)
        {
            $group[] =&$this->form->createElement("static", "", "", $value);
            $group[] =&$this->form->createElement("select", $field, "", $this->yesNo);
            $group[] =&$this->form->createElement("text", "{$field}_result");
            $group[] =&$this->form->createElement("select", "{$field}_result_units", "", array(null=>"","micromoles"=>"umol/L", "millimole"=>"mmol/L","pmol"=>"pmol/L","milliunits"=>"mU/L", "international_units"=>"IU/L", "sec"=>"sec", "x10_9"=>"x10^9/L", "x10_12"=>"x10^12/L", "g/dL"=>"g/dL", "mg/dL"=>"mg/dL", "d/L"=>"d/L", "g/L"=>"g/L", "fl"=>"fL", "pg"=>"pg", "not_answered"=>"Not Answered"));
            $group[] =&$this->form->createElement("text", "{$field}_normal_range");
            $this->form->addGroup($group, "{$field}_gr", "", $this->_GUIDelimiter, false);
            unset($group);
            $this->XINRegisterRule("$field", array("$field{@}=={@}"), "Required", "{$field}_gr");
            $this->XINRegisterRule("{$field}_result", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
            //if ($field == "2_ht") { 
            //    $this->XINRegisterRule("{$field}_result_units", array("{$field}_result_units{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
            //} else{
            //    $this->XINRegisterRule("{$field}_result_units", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
            //}
            //$this->XINRegisterRule("{$field}_normal_range", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
                $this->XINRegisterRule("{$field}_result_units", array("{$field}_result_units{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                $this->XINRegisterRule("{$field}_normal_range", array("{$field}_normal_range{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
        }

        $this->form->addElement("header", null, "<b>Biochemistry:</b>");
        $group[] =&$this->form->createElement("static", "", null);
        $group[] =&$this->form->createElement("static", "test_done_header", null);
        $group[] =&$this->form->createElement("static", "test_result_header", null);
        $group[] =&$this->form->createElement("static", "units_header", null);
        $group[] =&$this->form->createElement("static", "normal_range_header", null);
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);

        foreach ($questions_biochemistry as $field=>$value)
        {
            if (!preg_match('/\_other$/', $field)) {
                $group[] =&$this->form->createElement("static", "", "", $value);
                $group[] =&$this->form->createElement("select", $field, "", $this->yesNo);
                $group[] =&$this->form->createElement("text", "{$field}_result");
                $group[] =&$this->form->createElement("select", "{$field}_result_units", "", array(null=>"", "micromoles"=>"umol/L", "millimole"=>"mmol/L", "pmol"=>"pmol/L", "milliunits"=>"mU/L", "g/dL"=>"g/dL", "mg/dL"=>"mg/dL", "d/L"=>"d/L", "grams"=>"g/L", "international_units"=>"IU/L", "sec"=>"sec", "not_answered"=>"Not Answered"));
                $group[] =&$this->form->createElement("text", "{$field}_normal_range");
                $this->form->addGroup($group, "{$field}_gr", "", $this->_GUIDelimiter, false);
                unset($group);
                $this->XINRegisterRule("$field", array("$field{@}=={@}"), "Required", "{$field}_gr");
                $this->XINRegisterRule("{$field}_result", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
                if ($visit_label != "POIEP00" && $visit_label != "POICA00" && ($field == "magnesium" || $field == "creatine_kinase" || $field == "uric_acid")) {
                    $this->XINRegisterRule("$field", array("$field{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("{$field}_result", array("$field_result{@}=={@}NEVER_REQUIRED"));
                }
                if ($field == 'free_t4' || $field == "free_t3") {
                    $this->XINRegisterRule("$field", array("$field{@}=={@}NEVER_REQUIRED"));
                }
                if ($field == '18_hba1c' || $field == "21_inr") {
              //      $this->XINRegisterRule("{$field}_result_units", array("{$field}_result_units{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
              //      $this->XINRegisterRule("{$field}_normal_range", array("{$field}_normal_range{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                } else {
              //      $this->XINRegisterRule("{$field}_result_units", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
              //      $this->XINRegisterRule("{$field}_normal_range", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
                }
            } else {
                $group[] =&$this->form->createElement("static", "", "", $value);
                $group[] =&$this->form->createElement("text", "$field");
                $group[] =&$this->form->createElement("text", "{$field}_result");
                $group[] =&$this->form->createElement("text", "{$field}_result_units");
                $group[] =&$this->form->createElement("text", "{$field}_normal_range");
                $this->form->addGroup($group, "{$field}_gr", "", $this->_GUIDelimiter, false);
                unset($group);
                $this->XINRegisterRule("$field", array("$field{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                $this->XINRegisterRule("{$field}_result", array("{$field}{@}!={@}"), "All fields are required if test was done", "{$field}_gr");
                //$this->XINRegisterRule("{$field}_result_units", array("{$field}_result_units{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                //$this->XINRegisterRule("{$field}_normal_range", array("{$field}{@}!={@}"), "All fields are required if test was done", "{$field}_gr");
            }
                $this->XINRegisterRule("{$field}_result_units", array("{$field}_result_units{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                $this->XINRegisterRule("{$field}_normal_range", array("{$field}_normal_range{@}=={@}NEVER_REQUIRED"), "{$field}_gr");

        }

        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("header", null, "<b>Lipid profile (non-fasting):</b>");
        $questions_lipid = array("lipid_triglycerides"=>"Triglycerides", "lipid_cholesterol"=>"Cholesterol", "lipid_HDL"=>"HDL", "lipid_LDL"=>"LDL", "lipid_TC_HDL_ratio"=>"TC/HDL ratio");

        $group[] =&$this->form->createElement("static", "", null);
        $group[] =&$this->form->createElement("static", "test_done_header", null);
        $group[] =&$this->form->createElement("static", "test_result_header", null);
        $group[] =&$this->form->createElement("static", "units_header", null);
        $group[] =&$this->form->createElement("static", "normal_range_header", null);
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);

        foreach ($questions_lipid as $field=>$value)
        {
            $group[] =&$this->form->createElement("static", "", "", $value);
            $group[] =&$this->form->createElement("select", $field, "", $this->yesNo);
            $group[] =&$this->form->createElement("text", "{$field}_result");
            $group[] =&$this->form->createElement("select", "{$field}_result_units", "", array(null=>"", "millimole"=>"mmol/L", "not_answered"=>"Not Answered"));
            $group[] =&$this->form->createElement("text", "{$field}_normal_range");
            $this->form->addGroup($group, "{$field}_gr", "", $this->_GUIDelimiter, false);
            unset($group);
            $this->XINRegisterRule("$field", array("$field{@}=={@}"), "Required", "{$field}_gr");
            $this->XINRegisterRule("{$field}_result", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
            $this->XINRegisterRule("{$field}_result_units", array("{$field}_result_units{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
            $this->XINRegisterRule("{$field}_normal_range", array("{$field}_normal_range{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
        }

        foreach ($questions_lipid as $field=>$value)
        {
            if ($visit_label != "PREEL00" && $visit_label != "POIEP00" && $visit_label != "POICA00") {
                $this->XINRegisterRule("{$field}", array("{$field}{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                $this->XINRegisterRule("{$field}_result", array("{$field}_result{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                $this->XINRegisterRule("{$field}_result_units", array("{$field}_result_units{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                $this->XINRegisterRule("{$field}_normal_range", array("{$field}_normal_range{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
            }
        }

        $this->form->addElement("static", null, "</br>");

		$url = "main.php?test_name=".$this->testName."&candID=".$_REQUEST['candID']."&sessionID=".$sessionid."&commentID=".$commentid."&subtest=".$_REQUEST['subtest'];

	}

        function nextPage()
        {
                $db =& Database::singleton();
                $record = $db->select("SELECT subtest_name from instrument_subtests where test_name like '%$this->testName%'");
                $thisPage = substr($_REQUEST['subtest'], -1);
                $nextPage = $thisPage + 1;
                $size = sizeof($record);

                if ($thisPage < $size)
                {
                        $url = "main.php?test_name=".$this->testName."&candID=".$_REQUEST['candID']."&sessionID=".$_REQUEST['sessionID']."&commentID=".$this->commentID."&subtest=".$this->testName."_page".$nextPage;
                        $this->form->addElement("link", null, "", $url, $this->indent . $this->indent . $this->indent . $this->indent .$this->indent .$this->indent .$this->indent . "Next Page (is this page saved?)");
                }
        }

       function score() {

        //get the saved scores
        $db =& Database::singleton();
        if(PEAR::isError($db)) {
                        return PEAR::raiseError ("Could not connect to database".$db->getMessage());
        }

        $source = $db->pselectOne("SELECT lab_source FROM $this->table WHERE CommentID = '$this->commentID'");
        if (PEAR::isError($source)) {
                return PEAR::raiseError("Could not retrieve scores: " . $source->getMessage());
        }

        if ($source == 'stopad') {
        //null scores
        $this->_nullScores($this->scoreLabels);
            $candid = $db->pselectOne("SELECT candid FROM session WHERE id = '{$this->getSessionID()}'");
            $gender = $db->pselectOne("SELECT Gender FROM candidate WHERE candid = '$candid'");
            $visit_label = $db->pselectOne("SELECT visit_label FROM session WHERE id = '{$this->getSessionID()}'");
            $scores["1_hb_result_units"] = 'g/L';
            if ($gender == 'Male') {
             $scores["1_hb_normal_range"] = '140-180';
             $scores["2_ht_normal_range"] = '0.42-0.52';
             $scores["4_rbc_normal_range"] = '4.70-6.10';
            } elseif ($gender == 'Female') {
             $scores["1_hb_normal_range"] = '120-160';
             $scores["2_ht_normal_range"] = '0.37-0.47';
             $scores["4_rbc_normal_range"] = '4.20-5.40';
            }
            $scores["2_ht_result_units"] = '';
            $scores["3_wbc_result_units"] = 'x10_9';
            $scores["3_wbc_normal_range"] = '4.8-10.8';
            $scores["4_rbc_result_units"] = 'x10_12';
            $scores["5_platelet_result_units"] = 'x10_9';
            $scores["5_platelet_normal_range"] = '130-400';
            $scores["6_sodium_result_units"] = 'millimole';
            $scores["6_sodium_normal_range"] = '133-146';
            $scores["7_potassium_result_units"] = 'millimole';
            $scores["7_potassium_normal_range"] = '3.5-5.1';
            $scores["8_chloride_result_units"] = 'millimole';
            $scores["8_chloride_normal_range"] = '97-110';
            $scores["9_urea_result_units"] = 'millimole';
            $scores["9_urea_normal_range"] = '1.7-8.9';
            $scores["10_creatinine_result_units"] = 'micromoles';
            $scores["10_creatinine_normal_range"] = '44-123';
            $scores["11_protein_tot_result_units"] = 'grams';
            $scores["11_protein_tot_normal_range"] = '60-80';
            $scores["12_bilirubin_tot_result_units"] = 'micromoles';
            $scores["12_bilirubin_tot_normal_range"] = '3.6-25.2';
            $scores["13_alk_phosph_result_units"] = 'international_units';
            $scores["13_alk_phosph_normal_range"] = '13-113';
            $scores["14_alt_result_units"] = 'international_units';
            $scores["14_alt_normal_range"] = '5-60';
            $scores["15_ast_result_units"] = 'international_units';
            $scores["15_ast_normal_range"] = '10-42';
            $scores["16_albumin_result_units"] = 'grams';
            $scores["16_albumin_normal_range"] = '32-46';
            $scores["17_ggt_result_units"] = 'international_units';
            $scores["17_ggt_normal_range"] = '7-64';
            $scores["18_hba1c_result_units"] = 'grams';
            $scores["18_hba1c_normal_range"] = '0.05-0.06';
            $scores["19_tsh_result_units"] = 'milliunits';
            $scores["19_tsh_normal_range"] = '0.34-5.60';
            $scores["19_5_b12_result_units"] = 'pmol';
            $scores["19_5_b12_normal_range"] = '100-550';
            $scores["20_pt_result_units"] = 'sec';
            $scores["20_pt_normal_range"] = '9.5-12.3';
            $scores["21_inr_result_units"] = '';
            $scores["21_inr_normal_range"] = '0.9-1.1';
            $scores["22_ptt_result_units"] = 'sec';
            $scores["22_ptt_normal_range"] = '25-41';
            $scores["magnesium_result_units"] = 'millimole';
            $scores["magnesium_normal_range"] = '0.74-1.02';
            $scores["creatine_kinase_result_units"] = 'international_units';
            if ($gender == 'Male') {
             $scores["creatine_kinase_normal_range"] = '20-180';
            } elseif ($gender == 'Female') {
             $scores["creatine_kinase_normal_range"] = '20-135';
            }
            $scores["uric_acid_result_units"] = 'micromoles';
            $scores["uric_acid_normal_range"] = '150-460';
            $scores["free_t4_result_units"] = 'pmol';
            $scores["free_t3_result_units"] = 'pmol';
            $scores["lipid_triglycerides_result_units"] = 'millimole';
            $scores["lipid_triglycerides_normal_range"] = '0.40-1.80';
            $scores["lipid_cholesterol_result_units"] = 'millimole';
            $scores["lipid_cholesterol_normal_range"] = '2.8-5.2';
            $scores["lipid_HDL_result_units"] = 'millimole';
            $scores["lipid_HDL_normal_range"] = '0.90-2.00';
            $scores["lipid_LDL_result_units"] = 'millimole';
            $scores["lipid_LDL_normal_range"] = '0.00-3.40';


            // save scores
            $resultScores = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));
            if($db->isError($resultScores)) {
                return PEAR::raiseError("Could not save total score: ". $resultScores->getMessage());
            }
        }

       }

}
?>

<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_lab extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;


	var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered", "not_applicable"=>"Not Applicable");
	var $lowHigh = array(null=>"", "low"=>"Low", "high"=>"High", "panic"=>"Panic", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered");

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
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'Examiner'); 
		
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
    	$education = array_combine(range(0, 30), range(0, 30));
    	$education = array(null=>'') + $education + array("not_answered"=>"Not Answered");

		$this->form->addElement("header", null, "Lab Visit");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "lab_source", "Was this lab done at the Stop-AD Centre or at an external laboratory?", array(null=>"", "stopad"=>"Stop-AD Centre", "external_lab"=>"External laboratory", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("lab_source", array("lab_source{@}=={@}NEVER_REQUIRED"));
        $this->form->addElement("header", null, "<b>CBC:</b>");

        $questions_CBC = array("1_hb"=>"1. HB", "2_ht"=>"2. HT", "3_wbc"=>"3. WBC", "4_rbc"=>"4. RBC", "5_platelet"=>"5. Platelet");
        $questions_biochemistry = array("6_sodium"=>"6. Sodium", "7_potassium"=>"7. Potassium", "8_chloride"=>"8. Chloride", "9_urea"=>"9. Urea", "10_creatinine"=>"10. Creatinine", "11_protein_tot"=>"11. Protein total", "12_bilirubin_tot"=>"12. Bilirubine total", "13_alk_phosph"=>"13. Phosphatase Alkalin", "14_alt"=>"14. ALT", "15_ast"=>"15. AST", "16_albumin"=>"16. Albumin", "17_ggt"=>"17. GGT", "18_hba1c"=>"18. HBA1C", "19_tsh"=>"19. TSH", "20_pt"=>"20. PT", "21_inr"=>"21. INR", "22_ptt"=>"22. PPT", "23_other"=>"23. Other");

        $group[] =&$this->form->createElement("static", "", null);
        $group[] =&$this->form->createElement("static", "test_done_header", null);
        $group[] =&$this->form->createElement("static", "test_result_header", null);
        $group[] =&$this->form->createElement("static", "units_header", null);
        $group[] =&$this->form->createElement("static", "normal_range_header", null);
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);

        foreach ($questions_CBC as $field=>$value)
        {
            $group[] =&$this->form->createElement("static", "", "", $value);
            $group[] =&$this->form->createElement("select", $field, "", $this->yesNo);
            $group[] =&$this->form->createElement("text", "{$field}_result");
            $group[] =&$this->form->createElement("select", "{$field}_result_units", "", array(null=>"", "x10_9"=>"x10^9/L", "x10_12"=>"x10^12/L", "g/L"=>"g/L", "fl"=>"fL", "pg"=>"pg", "not_answered"=>"Not Answered"));
            $group[] =&$this->form->createElement("text", "{$field}_normal_range");
            $this->form->addGroup($group, "{$field}_gr", "", $this->_GUIDelimiter, false);
            unset($group);
            $this->XINRegisterRule("$field", array("$field{@}=={@}"), "Required", "{$field}_gr");
            $this->XINRegisterRule("{$field}_result", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
            if ($field == "2_ht") { 
                $this->XINRegisterRule("{$field}_result_units", array("{$field}_result_units{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
            } else{
                $this->XINRegisterRule("{$field}_result_units", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
            }
            $this->XINRegisterRule("{$field}_normal_range", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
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
            if ($field != "23_other") {
                $group[] =&$this->form->createElement("static", "", "", $value);
                $group[] =&$this->form->createElement("select", $field, "", $this->yesNo);
                $group[] =&$this->form->createElement("text", "{$field}_result");
                $group[] =&$this->form->createElement("select", "{$field}_result_units", "", array(null=>"", "micromoles"=>"umol/L", "millimole"=>"mmol/L", "milliunits"=>"mU/L", "grams"=>"g/L", "international_units"=>"IU/L", "sec"=>"sec", "not_answered"=>"Not Answered"));
                $group[] =&$this->form->createElement("text", "{$field}_normal_range");
                $this->form->addGroup($group, "{$field}_gr", "", $this->_GUIDelimiter, false);
                unset($group);
                $this->XINRegisterRule("$field", array("$field{@}=={@}"), "Required", "{$field}_gr");
                $this->XINRegisterRule("{$field}_result", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
                if ($field == '18_hba1c' || $field == "21_inr") {
                    $this->XINRegisterRule("{$field}_result_units", array("{$field}_result_units{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                    $this->XINRegisterRule("{$field}_normal_range", array("{$field}_normal_range{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                } else {
                    $this->XINRegisterRule("{$field}_result_units", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
                    $this->XINRegisterRule("{$field}_normal_range", array("{$field}{@}=={@}yes"), "All fields are required if test was done", "{$field}_gr");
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
                $this->XINRegisterRule("{$field}_result_units", array("{$field}_result_units{@}=={@}NEVER_REQUIRED"), "{$field}_gr");
                $this->XINRegisterRule("{$field}_normal_range", array("{$field}{@}!={@}"), "All fields are required if test was done", "{$field}_gr");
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
	
}
?>

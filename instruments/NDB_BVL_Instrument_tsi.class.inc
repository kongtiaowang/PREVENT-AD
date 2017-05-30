<?php

require_once('RequiredIf.inc');


class NDB_BVL_Instrument_tsi extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
	var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
	var $yesNoNotapplicable = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_applicable"=>"Not Applicable", "not_answered"=>"Not Answered");
	var $dateOptions = array();
/*
	var $education_choices = array(null => "", "not_answered" => "Not Answered", "j_high" => "Junior High", "some_hs" => "Some Highschool", "some_college_12yr_degree" => "Some College 12yr Degree", "college_degree" => "College Degree", "some_grad_level" => "Some Graduate Level", "grad_degree" => "Graduate Degree");
*/	
	/*
	INSERT INTO test_names VALUES ('', 'tsi', 'Telephone Screening Interview', '0', '1');

	INSERT INTO instrument_subtests VALUES('', 'tsi', 'tsi_page1', 'Exclusionary Factors', 1);
	INSERT INTO instrument_subtests VALUES('', 'tsi', 'tsi_page2', 'Medical History or MRI/Sedation', 2);
	INSERT INTO instrument_subtests VALUES('', 'tsi', 'tsi_page3', 'Medical Records / Research Staff', 3);

	INSERT INTO test_battery VALUES ('', 'tsi', '150', '210', 'Y', 'Screening', '1');
	INSERT INTO test_battery VALUES ('', 'tsi', '300', '420', 'Y', 'Screening', '2');
	INSERT INTO test_battery VALUES ('', 'tsi', '150', '420', 'Y', 'Screening', '3');
	
	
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
		$this->form = new LorisForm('test_form');
		$this->page = $page;            // page label (number or
		// string - used by
		// user-defined child classes)

		// set the object properties
		$this->testName = "tsi";           // test_names.Test_name
		$this->table = 'tsi';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', 'age');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'UserID', 'Testdate',  'Window_Difference', 'Candidate_Age'); 
		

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
		if(preg_match("/tsi(_page[0-9]+)/",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Telephone Screening Interview");
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
		// automatically adds examiner & date of administration
		$this->_addMetadataFields();

        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");


		$config =& NDB_Config::singleton();

	        $this->dateOptions = array(
        	'language' => 'en',
        	'format'   => 'YMd',
        	'minYear'  => $config->getSetting('startYear') - 91,
        	'maxYear'  => $config->getSetting('endYear') - 68,
        	'addEmptyOption' => true,
        	'emptyOptionValue' => null
	    	);
/*        
		$nonAskedQuestions = array("Subject's Name",
		"Subject ID:",
		"Date of Contact:", 
		"Date of Birth:",
		"Contacted By:",
		"Subject's Gender: $this->indent Subject's Age (in months):");
		foreach ($nonAskedQuestions as $field) {
		    if($field == "Date of Contact:"){
		        $this->addDateElement("contact", $field);
		    }
		    elseif($field == "Contacted By:"){
		        $this->form->addElement("text", "contacted_by", $field);
    	        $this->XINRegisterRule ( "contacted_by", array ("contact_date_status{@}!={@}not_answered"), "Please enter person who contacted" );

		    }
		    else{
		        $this->form->addElement('static', null, $field);
		    }
		}
*/
		
    	$config =& NDB_Config::singleton();
        
        $this->dateOptions = array(
            'language' => 'en',
            'format'   => 'YMd',
            'minYear'  => $config->getSetting('startYear') - 91,
            'maxYear'  => $config->getSetting('endYear') - 68,
            'addEmptyOption' => true,
            'emptyOptionValue' => null
    	);
		
	  // $this->addDateElement('candidate_dob', "Date of Birth:");
       
/*
        $nonAskedQuestions = array("<br>Parent's Telephone:",
		"Parent's Address:",
		"$this->indent a) Older sibling",
		"$this->indent b) other siblings:",
		"Nature of Referral:",
		"SUBJECT  Ever been a patient at UNC?");
		foreach ($nonAskedQuestions as $field) {
			$this->form->addElement('static', null, $field);
		}*/
	}

	function _page1(){

		$this->form->addElement('header', 'instrument_title', "Telephone Screening Interview");
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");

                $ages = array_combine(range(30, 110), range(30, 110));
                $ages = array(null=>'') + $ages + array("not_answered"=>"Not Answered");
                //$education = array_combine(range(0, 30), range(0, 30));
                //$education = array(null=>'') + $education + array("not_answered"=>"Not Answered");

		$this->form->addElement("select", "age", "Age: 55 or over?", $this->yesNo);
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, $this->indent . "<b>If no, stop.</b>");
        	$this->form->addElement("static", null, "</br>");
		//$this->form->addElement("select", "education", "Years of education completed:", $education);
		
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("header", null, "Alzheimer-like dementia family history:");
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("select", "family_history", "Did your mother, father, sister or brother suffer from memory loss that was severe enough to affect daily functioning?", $this->yesNo);
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, $this->indent . "<b>If no, stop.</b>");
		$this->form->addElement("select", "family_affected", "Which of your relative(s) was affected?", array(null=>"", "mother"=>"Mother", "father"=>"Father", "brother"=>"Brother", "sister"=>"Sister", "not_answered"=>"Not Answered"));
		$this->addTextAreaElement("family_age_begin", "At what age (about) did your relative's memory trouble begin?");
		$this->form->addElement("select", "family_trouble_nature", "Did the trouble come on gradually or suddenly?", array(null=>"", "gradually"=>"Gradually", "suddenly"=>"Suddenly", "not_answered"=>"Not Answered")); 
		$this->form->addElement("select", "family_trouble_worsen", "Did the problem get worse over time?", $this->yesNo);
		$this->form->addElement("select", "family_trouble_worsen_nature", $this->indent . "If yes, was it gradual or sudden?", array(null=>"", "gradual"=>"Gradual", "sudden"=>"Sudden", "not_answered"=>"Not Answered"));
		$this->XINRegisterRule("family_trouble_worsen_nature", array("family_trouble_worsen{@}=={@}yes"), "Required if specified 'yes'"); 
		$this->form->addElement("select", "family_trouble_doctor", "Did your relative ever see a doctor about his/her memory trouble?", $this->yesNo);
		$this->addTextAreaElement("family_trouble_reason", $this->indent . "If yes, what did the doctor say was the cause of the trouble?", array("family_trouble_doctor{@}=={@}yes"), "Required if specified 'yes'");
		$this->form->addElement("select", "family_deceased_autopsy", "If deceased, was an autopsy performed? (Choose 'Not Applicable' if not deceased)", $this->yesNoNotapplicable);
		$this->XINRegisterRule("family_deceased_autopsy", array("family_deceased_autopsy{@}=={@}NEVER_REQUIRED"));
		$this->addTextAreaElement("family_autopsy_diagnosis", $this->indent . "If yes, what was the autopsy diagnosis?", array("family_deceased_autopsy{@}=={@}yes"), "Required if specified 'yes'");
        $this->form->addElement("static", null, "</br>");
		$this->addTextAreaElement("participant_health", "Participant health status:"); 
		$this->addTextAreaElement("medication_list", "Medication list:"); 
		$this->form->addElement("select", "collateral_respondent", "Does participant have a collateral respondent?", $this->yesNo);
		$this->form->addElement("select", "eligibility_screening_visit", "Eligible for screening visit?", $this->yesNo);
		$this->addTextAreaElement("non_eligibility_reason", $this->indent . "If no, give reason:", array("eligibility_screening_visit{@}=={@}no"), "Required if specified 'no'"); 
		$this->form->addElement("select", "willingness_appointment", "Willing to be scheduled for an appointment?", $this->yesNo);
		$this->form->addElement("select", "other_studies", "If not eligible, willing to be contacted or referred for other studies?", $this->yesNo);
		$this->XINRegisterRule("other_studies", array("other_studies{@}=={@}NEVER_REQUIRED"));
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
//		$this->addTextAreaElement("coder","Person performing questionnaire:"); 
		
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

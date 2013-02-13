<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_enrollment extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;


	var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");

	/*
	INSERT INTO test_names VALUES ('', 'enrollment', 'Enrollment Visit', '0', '1', NULL);

	INSERT INTO instrument_subtests VALUES('', 'enrollment', 'enrollment_page1', 'Enrollment Visit', 1);

	INSERT INTO test_battery VALUES ('', 'enrollment', '15000', '33000', 'Y', 'Visit', '1');
	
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
		$this->testName = "enrollment";           // test_names.Test_name
		$this->table = 'enrollment';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken", '3_med1', '3_med2', '3_med3', '3_med4', '3_med5');

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_hospitalization');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'Examiner', 'comments'); 
		
	     $this->localDefaults = array_merge($this->localDefaults, array());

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
		if(ereg("enrollment(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Enrollment Visit");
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

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("header", null, "Enrollment Visit");
        $this->form->addElement("static", null, "</br>");
        $AECommentID = $this->getAE();
        /*
		$AEurl = "main.php?test_name=adverse_events&candID=".$_REQUEST['candID']."&sessionID=".$_REQUEST['sessionID']."&commentID=".$AECommentID;//$this->commentID;
		$this->form->addElement("link", null, "<i>If applicable, fill out AE and/or SAE form here after filling out this form and saving your data.</i>", $AEurl, "AE/SAE form"); */
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "1_hospitalization", "1. Since the date of the last visit, has the participant been hospitalized?", $this->yesNo);
	
		//$this->form->addElement("link", null, $this->indent . "<i>If yes, fill out AE and/or SAE form here >>> </i>", $url, "AE/SAE form");
		$this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form</i>");

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", null, "2. Since the date of the last visit, has the participant:"); 
        $this->form->addElement("select", "2_new_symptoms", $this->indent . "a. Experienced new symptom(s)?", $this->yesNo); 
        $this->form->addElement("select", "2_new_conditions", $this->indent . "b. Been diagnosed with new disease(s)/condition(s)?", $this->yesNo);
        $this->form->addElement("select", "2_worsened_condition", $this->indent . "c. Had a pre-existing disease/condition worsened?", $this->yesNo);
		$this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form</i>");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "3_medication_changes", "3. Since the date of the last visit, have there been changes in the participant's current medication?", $this->yesNo);
		$this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form (if required) and/or indicate changes below.</i>");

        for ($i=1; $i<6; $i++)
        {
		    $this->addTextElement("3_med{$i}_name", $this->indent . "$i) Medication:", array("3_med{$i}_name{@}=={@}NEVER_REQUIRED")); 
		    $this->addTextElement("3_med{$i}_previous_dosage", $this->indent . $this->indent . "Previous dosage:", array("3_med{$i}_name{@}!={@}"), "Required"); 
		    $this->addTextElement("3_med{$i}_new_dosage", $this->indent . $this->indent . "New dosage:", array("3_med{$i}_name{@}!={@}"), "Required"); 
		    $this->form->addElement("select", "3_med{$i}_discontinued", $this->indent . $this->indent . "Discontinued?", $this->yesNo); 
		    $this->addDateElement("3_med$i", $this->indent . $this->indent . "Date of change:"); 
            $this->XINRegisterRule("3_med{$i}_discontinued", array("3_med{$i}_name{@}!={@}"), "Required");
            $this->XINRegisterRule("3_med{$i}_date", array("3_med{$i}_name{@}!={@}", "3_med{$i}_date_status{@}=={@}"), "Date or Not Answered required", "3_med{$i}_date_group");
            $this->XINRegisterRule("3_med{$i}_date_status", array("3_med{$i}_name{@}!={@}", "3_med{$i}_date{@}=={@}"), "Date or Not Answered required", "3_med{$i}_date_group");
        }

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "4. Blood collection (fill out only if collected)");
		$this->form->addElement("select", "4_a_blood_labs", $this->indent . "a. Was blood collected for routine labs at this visit?", $this->yesNo);
        $this->XINRegisterRule("4_a_blood_labs", array("4_a_blood_labs{@}=={@}NEVER_REQUIRED"));
        $this->addTextAreaElement("4_blood_labs_specify", $this->indent . $this->indent . "If no, reason: ", array("4_a_blood_labs{@}=={@}no"), "Required if not collected");
		$this->form->addElement("select", "4_b_blood_biosamples", $this->indent . "b. Was blood collected for biosamples at this visit?", $this->yesNo);
        $this->XINRegisterRule("4_a_blood_biosamples", array("4_a_blood_biosamples{@}=={@}NEVER_REQUIRED"));
        $this->addTextAreaElement("4_blood_biosamples_specify", $this->indent . $this->indent . "If no, reason: ", array("4_b_blood_biosamples{@}=={@}no"), "Required if not collected");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("static", null, "5. Urine collection (fill out only if collected)");
		$this->form->addElement("select", "5_a_urinalysis_chemstrip", $this->indent . "a. Was urinalysis by Chemstrip done at this visit?", $this->yesNo);
        $this->XINRegisterRule("5_a_urinalysis_chemstrip", array("5_a_urinalysis_chemstrip{@}=={@}NEVER_REQUIRED"));
        $this->addTextAreaElement("5_a_urinalysis_chemstrip_specify", $this->indent . $this->indent . "If no, reason: ", array("5_a_urinalysis_chemstrip{@}=={@}no"), "Required if not collected");
		$this->form->addElement("select", "5_b_urinalysis_biosamples", $this->indent . "b. Was urine collected for biosamples at this visit?", $this->yesNo);
        $this->XINRegisterRule("5_a_urinalysis_biosamples", array("5_a_urinalysis_biosamples{@}=={@}NEVER_REQUIRED"));
        $this->addTextAreaElement("5_b_urinalysis_biosamples_specify", $this->indent . $this->indent . "If no, reason: ", array("5_b_urinalysis_biosamples_specify{@}=={@}no"), "Required if not collected");
		$this->form->addElement("select", "5_glucose", $this->indent . $this->indent . "Glucose:", array(null=>"", "normal"=>"Normal", "50"=>"50mg/dl", "100"=>"100mg/dl", "300"=>"300mg/dl", "1000"=>"1000mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "5_protein", $this->indent . $this->indent . "Protein:", array(null=>"", "negative"=>"Negative", "30"=>"+30mg/dl", "100"=>"+100mg/dl", "500"=>"+500mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));
		$this->XINRegisterRule("5_glucose", array("5_urinalysis_chemstrip{@}=={@}yes"), "Required if urinalysis done");
		$this->XINRegisterRule("5_protein", array("5_urinalysis_chemstrip{@}=={@}yes"), "Required if urinalysis done");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "6_EKG", "6. Was resting EKG done at this visit?", $this->yesNo);
		$this->addTextAreaElement("6_EKG_no_reason", $this->indent . "If no, reason:", array("6_EKG{@}=={@}no"), "Required if you specified 'no'"); 
		$this->form->addElement("select", "6_EKG_result", $this->indent . "If yes, is resting EKG:", array(null=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered")); 
		$this->XINRegisterRule("6_EKG_result", array("6_EKG{@}=={@}yes"), "Required if EKG done");
		$this->addTextAreaElement("6_EKG_abnormal", $this->indent . "If abnormal, interpretation:", array("6_EKG_result{@}=={@}abnormal"), "Required if abnormal result"); 
        
        $this->form->addElement("static", null, "7. Blood pressure");
		$this->addTextElement("bp_systolic", $this->indent . "Systolic:");
		$this->addTextElement("bp_diastolic", $this->indent . "Diastolic:");
        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "8_bp_normal", "8. Are the BP values recorded considred to be in the normal range?", $this->yesNo); 
        $this->form->addElement("static", null, $this->indent . "<i>If no, report as an AE.</i>");
        $this->form->addElement("static", null, "</br>");
		$this->addTextElement("9_pulse", "9. Pulse (?/min):"); 
		$this->form->addElement("select", "9_pulse_regularity", $this->indent . "Is pulse regular or irregular?", array(null=>"", "regular"=>"Regular", "irregular"=>"Irregular", "not_answered"=>"Not Answered"));

		$this->form->addElement("header", null, "<b>10. Neuroimaging Study</b>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "10_neuroimaging_a", "10. A. Is participant willing to participate in the imaging study?", $this->yesNo);
        $this->form->addElement("select", "10_neuroimaging_b", $this->indent . "B. Has participant signed consent for the imaging study?", $this->yesNo);
        $this->form->addElement("select", "10_neuroimaging_c", $this->indent . "C. Did participant complete the first MRI Scan?", $this->yesNo);
        $this->form->addElement("static", null, $this->indent . "If yes, appointment to be scheduled for second MRI");
        $this->XINRegisterRule("10_neuroimaging_b", array("10_neuroimaging_a{@}!={@}no"), "Required if willing to participate");
        $this->XINRegisterRule("10_neuroimaging_c", array("10_neuroimaging_a{@}!={@}no"), "Required if willing to participate");
        $this->addTextAreaElement("10_no_MRI_reason", $this->indent . $this->indent . "If no, reason:", array("10_neuroimaging_c{@}=={@}no"), "Required if no MRI");
        $this->form->addElement("static", null, $this->indent . $this->indent . "If no, first MRI to be rescheduled");
        $this->form->addElement("static", null, "</br>");


		$this->form->addElement("header", null, "Lumbar Puncture Study");
        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "11_LP_a", "11. A. Has participant viewed the LP video?", $this->yesNo);
		$this->addTextAreaElement("11_LP_a_no_reason", $this->indent . $this->indent . "If no, reason:", array("11_LP_a{@}=={@}no"), "Required if you specified 'no'");
		$this->form->addElement("select", "11_LP_b", $this->indent . "B. Is participant willing to participate in the lumbar puncture study?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_applicable"=>"Not Applicable", "not_answered"=>"Not Answered"));
		$this->form->addElement("static", null, $this->indent . $this->indent . "<i>If Not Applicable, go to Question 12</i>");
        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "11_LP_c", $this->indent . "C. Has participant signed consent for the lumbar puncture study?", $this->yesNo);
        $this->XINRegisterRule("11_LP_c", array("11_LP_b{@}=={@}yes"), "Required if willing to participate");
        $this->form->addElement("static", null, $this->indent . $this->indent . "<i>If yes, appointment to be scheduled for Lumbar Puncture</i>");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("header", null, "Naproxen Trial");
        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "12_naproxen_a", "12. A. Is participant willing to participate in the naproxen pilot trial?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_applicable"=>"Not Applicable", "not_answered"=>"Not Answered"));
		$this->form->addElement("static", null, $this->indent . $this->indent . "<i>If Not Applicable, go to Question 13</i>");
        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "12_naproxen_b", $this->indent . "B. Has participant has signed consent for the naproxen pilot trial?", $this->yesNo);
        $this->XINRegisterRule("12_naproxen_b", array("12_naproxen_a{@}=={@}yes"), "Required if willing to participate");
        $this->form->addElement("static", null, $this->indent . $this->indent . "<i>If yes, appointment to be scheduled for Naproxen Pilot Trial</i>");
        $this->form->addElement("static", null, "</br>");


		$this->form->addElement("header", null, "Olfaction Testing");
        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "13_olfaction_a", "13. A. Is participant willing to undergo the olfaction testing?", $this->yesNo); 
		$this->form->addElement("select", "13_olfaction_b", $this->indent . "B. Has participant given signed consent for the olfaction testing?", $this->yesNo);
        $this->XINRegisterRule("13_olfaction_b", array("13_olfaction_a{@}=={@}yes"), "Required if willing to participate");
        $this->form->addElement("static", null, $this->indent . $this->indent . "<i>If yes, appointment to be scheduled for the olfaction BL visit (same as second MRI)</i>");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "14_risk_conditions", "14. Is there any condition that, in the opinion of the study physician, makes it medically inappropriate or risky for the participant to enroll in the trial?", $this->yesNo);
		$this->addTextAreaElement("14_risk_reason", $this->indent . "If yes, reason:", array("14_risk_conditions{@}=={@}yes"), "Required if you specified 'yes'");
        $this->form->addElement("static", null, "</br>");
		$this->addTextAreaElement("comments", $this->indent . "Comments:", array("comments{@}=={@}NEVER_REQUIRED")); 
        $this->form->addElement("static", null, "</br>");

	//	$url = "main.php?test_name=".$this->testName."&candID=".$_REQUEST['candID']."&sessionID=".$sessionid."&commentID=".$commentid."&subtest=".$_REQUEST['subtest'];
	//	$this->form->addElement("link", null, "Next", $url, 'Click here to verify or enter this data in the TSI');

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

        function getAE()
        {

           $db =& Database::singleton();
           $AECommentID = $db->selectOne("Select CommentID from flag where Test_name = 'adverse_events' and SessionID = '".$_REQUEST['sessionID']."'");
           return $AECommentID;
        }

}
?>

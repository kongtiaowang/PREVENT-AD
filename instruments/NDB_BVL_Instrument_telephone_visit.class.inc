<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_telephone_visit extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;


	var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");

	/*
	INSERT INTO test_names VALUES ('', 'telephone_visit', 'Telephone visit', '0', '1', NULL);

	INSERT INTO instrument_subtests VALUES('', 'telephone_visit', 'telephone_visit_page1', 'Telephone visit', 1);

	INSERT INTO test_battery VALUES ('', 'telephone_visit', '15000', '33000', 'Y', 'Visit', NULL, 'telephone_visit', '2');
	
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
		$this->testName = "telephone_visit";           // test_names.Test_name
		$this->table = 'telephone_visit';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array('Date_taken', '2_med1_start', '2_med2_start', '2_med3_start', '2_med4_start', '2_med5_start', '2_med1_stop', '2_med2_stop', '2_med3_stop', '2_med4_stop', '2_med5_stop');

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
		if(ereg("telephone_visit(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Telephone Visit");
        $this->form->addElement("static", null, "</br>");


		// automatically adds examiner & date of administration
		$this->_addMetadataFields();
        $this->form->addElement("static", null, "</br>");


	}

	function _page1(){

		$this->form->addElement("header", null, "Telephone visit");
        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "1_hospitalization", "1. Since the date of the last visit, has the participant been hospitalized?", $this->yesNo);
	
		$this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form </i>");

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "2_medication_changes", "2. Since the date of the last visit, were there changes in the participant's current medication?", $this->yesNo); 
		$this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form (if required) and/or indicate changes:</i>");
        $this->form->addElement("static", null, "</br>");


        for ($i=1; $i<6; $i++)
        {
		    $this->addTextElement("2_med{$i}_name", $this->indent . "$i) Medication:", array("2_med{$i}_name{@}=={@}NEVER_REQUIRED")); 
		    $this->addTextElement("2_med{$i}_dosage", $this->indent . $this->indent . "Dosage:", array("2_med{$i}_name{@}!={@}"), "Required"); 
		    $this->addDateElement("2_med{$i}_start", $this->indent . $this->indent . "Start date:"); 
		    $this->addDateElement("2_med{$i}_stop", $this->indent . $this->indent . "Stop date:"); 
            $this->XINRegisterRule("2_med{$i}_start_date", array("2_med{$i}_name{@}!={@}", "2_med{$i}_start_date_status{@}=={@}"), "Date or Not Answered required", "2_med{$i}_start_date_group");
            $this->XINRegisterRule("2_med{$i}_start_date_status", array("2_med{$i}_name{@}!={@}", "2_med{$i}_start_date{@}=={@}"), "Date or Not Answered required", "2_med{$i}_start_date_group");
            $this->XINRegisterRule("2_med{$i}_stop_date", array("2_med{$i}_name{@}!={@}", "2_med{$i}_stop_date_status{@}=={@}"), "Date or Not Answered required", "2_med{$i}_stop_date_group");
            $this->XINRegisterRule("2_med{$i}_stop_date_status", array("2_med{$i}_name{@}!={@}", "2_med{$i}_stop_date{@}=={@}"), "Date or Not Answered required", "2_med{$i}_stop_date_group");
        }

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", null, "3. Telephone Medical questionnaire"); 
		$this->form->addElement("static", null, $this->indent . "Since last visit, has the participant:"); 
		$this->form->addElement("select", "3_medical_questionnaire_a", $this->indent . "a. Had any signs or symptoms suggestive of an ulcer", $this->yesNo); 
		$this->form->addElement("select", "3_medical_questionnaire_b", $this->indent . "b. Been diagnosed with an uncomplicated ulcer", $this->yesNo); 
		$this->form->addElement("select", "3_medical_questionnaire_c", $this->indent . "c. Had a peptic ulcer complicated by peforation, hemorrhage or obstruction", $this->yesNo); 
		$this->form->addElement("static", "3_medical_questionnaire_d", $this->indent . "d. If the participant is currently experiencing any of the following symptoms or has experienced them since last visit, please select yes");
        $this->form->addElement("static", null, "</br>");
        $symptoms = array("drug_allergy"=>"Drug allergic reaction/hypersensitivity", "sinusitis"=>"Sinusitis", "smell_loss"=>"Loss of sense of smell", "pruritis"=>"Pruritis", "urticaria"=>"Urticaria", "pigmentation_changes"=>"Pigmentation changes", "erythema_rash"=>"Erythema multiforme/rash/redness", "bruising"=>"Bruising", "petechiae_purpura"=>"Petechiae/purpura", "epistaxis"=>"Epistaxis", "hemoptysis"=>"Hemoptysis", "hematemesis"=>"Hematemesis", "melena"=>"Melena", "rectal_bleeding"=>"Rectal bleeding", "hematochezia"=>"Hematochezia", "vaginal_bleeding"=>"Vaginal bleeding", "hematuria"=>"Hematuria", "anemia"=>"Anemia", "hemorrhage"=>"Hemorrhage", "urinary_reduction"=>"Sustained reduction in urinary output", "incontinence"=>"Incontinence", "shortness_of_breath"=>"Shortness of breath", "peripheral_oedema"=>"Peripheral oedema", "unexplained_weight_gain"=>"Unexplained weight gain", "unexplained_weight_loss"=>"Unexplained weight loss", "dysphagia"=>"Dysphagia", "dyspepsia"=>"Dyspepsia", "nausea"=>"Nausea", "acid_reflux"=>"Acid reflux", "other_abdominal_pain"=>"Other abdominal pain", "stomatitis_pharyngitis"=>"Stomatitis/pharyngitis", "vomiting"=>"Vomiting", "diarrhea"=>"Diarrhea", "costovertebral_tenderness_back"=>"Costovertebral angle tenderness in back", "lower_back_pain"=>"Lower back pain", "tinnitus"=>"Tinnitus", "dizziness_vertigo"=>"Dizziness/vertigo", "insomnia"=>"Insomnia", "headache"=>"Headache", "numbness_tingling"=>"Numbness/tingling", "tremor_shakiness"=>"Tremor/shakiness", "falls"=>"Falls", "fainting_syncopy"=>"Fainting/syncopy", "uncontrolled_high_blood_pressure"=>"Uncontrolled high blood pressure", "uncontrolled_hyperglycemia"=>"Uncontrolled hyperglycemia", "other_symptom1"=>"Other symptom #1:", "other_symptom2"=>"Other symptom #2:", "other_symptom3"=>"Other symptom #3:", "other_symptom4"=>"Other symptom #4:"); 


        foreach($symptoms as $s=>$t) {
            $this->form->addElement("select", $s, $this->indent. $this->indent . $t, array("no"=>"No", "mild"=>"Mild", "moderate"=>"Moderate", "severe"=>"Severe", "not_answered"=>"Not Answered"));
            if ($s == "hemorrhage" || preg_match('/other_symptom/', $s))
                $this->addTextAreaElement("{$s}_specify", $this->indent . $this->indent . $this->indent . "Specify:", array("{$s}{@}!={@}no"), "Specify symptom if it has been present");
        }

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "4. Since last visit, has the participant:");
		$this->form->addElement("select", "4_new_symptoms", $this->indent . "A. Experienced new symptom(s)?", $this->yesNo);
		$this->form->addElement("select", "4_new_conditions", $this->indent . "B. Beed diagnosed with new diease(s)/condition(s)?", $this->yesNo);
		$this->form->addElement("select", "4_worsened_conditions", $this->indent . "C. Had a pre-existing disease/condition worsen?", $this->yesNo);
		$this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form</i>");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("select", "5_continue_trial", "5. At this point, does the participant have any condition(s) that makes it medically inappropriate to continue the Naproxen trial?", $this->yesNo);
		$this->form->addElement("static", null, $this->indent . "<i>If yes, stop drug and fill out Study Treatment Interruption form</i>");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "6_drug_compliance", "6. How does participant consider his or her compliance with the stud drug?", array(null=>"", "perfect"=>"Perfect", "good"=>"Good", "poor"=>"Poor", "not_answered"=>"Not Answered"));

        $this->addTextAreaElement("comments", "Comments:");
        $this->XINRegisterRule("comments", array("comments{@}=={@}NEVER_REQUIRED"));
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

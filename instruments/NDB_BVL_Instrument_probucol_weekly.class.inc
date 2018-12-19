<?php

class NDB_BVL_Instrument_probucol_weekly extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $sessionID;
    var $timepoint;
    var $scoreLabels = array(
           );

    var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
    var $hereOther = array(null=>"", "here"=>"Here", "other"=>"Other Clinic?", "not_answered"=>"Not Answered");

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
        $this->page = $page;            // page label (number or
        // string - used by
        // user-defined child classes)

        // set the object properties
        $this->testName = "probucol_weekly";           // test_names.Test_name
        $this->table = 'probucol_weekly';              // name of database table corresponding to instrument
        // data keyed by commentID
        $this->commentID = $commentID;

        //The array of dates/timestamps to convert to database dates/timestamps
        //Any HTML_Quickform date elements must be listed here
        $this->dateTimeFields=array('Date_taken', );

        //The array of selects with multiple answers allowed
        //Any HTML_Quickform multiple selects must be listed here
        //$this->_selectMultipleElements = array("");

        $this->localDefaults = array_merge($this->localDefaults, array(""));

        $db =& Database::singleton();
        $this->sessionID = $_REQUEST['sessionID'];

        // required fields for data entry completion status

        $this->_requiredElements = array('Examiner', );

        $this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', );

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

        $visit_label = $db->pselectOne("SELECT Visit_label from session where ID =:sid", array("sid"=>$this->sessionID));
        $this->timepoint = substr($visit_label, 5, 2);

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
        if(preg_match("/probucol_weekly(_page[0-9]+)/",$this->page,$matches)){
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
        $this->form->addElement('header', 'instrument_title', "Probucol Weekly");
        $this->form->addElement("static", null, "</br>");


        // automatically adds examiner & date of administration
        $this->_addMetadataFields();
        $this->form->addElement("static", null, "</br>");

    }

    function _page1(){

        $this->form->addElement("header", null, "Probucol Weekly");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "1. Medical Questionnaire");
        $this->form->addElement("static", null, $this->indent . "If the participant is currently experiencing any of the following symptoms or has experienced them since last visit please check the boxes that apply");

        $this->form->addElement("static", null, "</br>");

        $db =& Database::singleton();

	$symptoms = array("drug_allergy"=>"Drug allergic reaction/hypersensitivity", "sinusitis"=>"Sinusitis", "smell_loss"=>"Loss of sense of smell", "pruritis"=>"Pruritis", "urticaria"=>"Urticaria", "pigmentation_changes"=>"Pigmentation changes", "erythema_rash"=>"Erythema multiforme/rash/redness/itching", "bruising"=>"Bruising", "petechiae_purpura"=>"Petechiae/purpura", "epistaxis"=>"Epistaxis", "hemoptysis"=>"Hemoptysis", "hematemesis"=>"Hematemesis", "melena"=>"Melena", "rectal_bleeding"=>"Rectal bleeding", "hematochezia"=>"Hematochezia", "vaginal_bleeding"=>"Vaginal bleeding", "hematuria"=>"Hematuria", "anemia"=>"Anemia", "hemorrhage"=>"Hemorrhage", "urinary_reduction"=>"Sustained reduction in urinary output", "incontinence"=>"Incontinence", "shortness_of_breath"=>"Shortness of breath", "peripheral_oedema"=>"Peripheral oedema", "unexplained_weight_gain"=>"Unexplained weight gain", "unexplained_weight_loss"=>"Unexplained weight loss", "acid_reflux_heartburn"=>"Acid reflux / heartburn", "dysphagia"=>"Dysphagia", "dyspepsia"=>"Dyspepsia", "nausea"=>"Nausea", "diarrhea"=>"Diarrhea", "back_pain"=>"Back pain", "tinnitus"=>"Tinnitus", "dizziness_vertigo"=>"Dizziness/vertigo", "insomnia"=>"Insomnia", "headache"=>"Headache", "numbness_tingling"=>"Numbness/tingling", "tremor_shakiness"=>"Tremor/shakiness", "falls"=>"Falls", "heart_palpitations"=>"Heart palpitations", "fainting"=>"Fainting", "lightheadedness"=>"Lightheadedness", "generalized_weakness"=>"Generalized weakness", "other_symptom1"=>"Other symptom #1:", "other_symptom2"=>"Other symptom #2:", "other_symptom3"=>"Other symptom #3:", "other_symptom4"=>"Other symptom #4:", "other_symptom5"=>"Other symptom #5:");

	foreach($symptoms as $s=>$t) {
	    $this->form->addElement("select", $s, $this->indent. $this->indent . $t, array("none"=>"None", "mild"=>"Mild", "moderate"=>"Moderate", "severe"=>"Severe", "new_worsening"=>"New - Worsening if yes check Open AE", "not_answered"=>"Not Answered"));
	    if ($s == "hemorrhage" || preg_match('/other_symptom/', $s))
	        $this->addTextAreaElement("{$s}_specify", $this->indent . $this->indent . $this->indent . "Specify:", array("{$s}{@}!={@}none"), "Specify required");
	}

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "2. Since last visit, has the participant:");
        $this->form->addElement("select", "hospitalized", $this->indent . "A. Has been hospitalized?", $this->yesNo);
        $this->addTextAreaElement("hospitalized_specify", $this->indent . $this->indent . "If yes, specify:", array("hospitalized{@}=={@}yes"), "If yes, specify");
        $this->form->addElement("select", "new_symptoms", $this->indent . "B. Experienced new symptom(s)", $this->yesNo);
        $this->form->addElement("select", "new_diagnosed", $this->indent . "C. Been diagnosed with new disease(s)/condition(s)", $this->yesNo);
        $this->form->addElement("select", "existing_worsened", $this->indent . "D. Worsened a pre-existing disease/condition?", $this->yesNo);
        $this->form->addElement("select", "undergone_medical", $this->indent . "E. Undergone a medical procedure (diagnosis or treamtment)?", $this->yesNo);
        $this->addTextAreaElement("undergone_medical_specify", $this->indent . $this->indent . "If yes, specify:", array("undergone_medical{@}=={@}yes"), "If yes, specify");
        $this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form</i>");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("select", "medication_changed", "3. Since A, were there changes in the participant's current medication?", $this->yesNo);
        $this->form->addElement("static", null, $this->indent . "<i>If no go to question 4</i>");

        $this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form (if required) and/or indicate changes in the CURRENT MEDICATION USE form, using the Reference list of drugs.</i>");

        $this->form->addElement("select", "resting_ekg", "4. Resting EKG done at this visit?", $this->yesNo);
        $this->form->addElement("select", "resting_ekg_yes_location", "If Yes", $this->hereOther);
        $this->XINRegisterRule("resting_ekg_yes_location", array("resting_ekg{@}=={@}yes"), "Required if yes");
        $this->addTextAreaElement("resting_ekg_yes_location_specify", $this->indent . "Specify:", array("resting_ekg_yes_location_specify{@}=={@}NEVER_REQUIRED"));
        $this->addTextAreaElement("resting_ekg_no_reason", $this->indent . "If No: Reason", array("resting_ekg{@}=={@}no"), "Required if specified 'No'");
        $this->form->addElement("select", "resting_ekg_interpretation", $this->indent . "Based on interpretation report, is resting EKG", array(null=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered"));
        $this->addTextAreaElement("resting_ekg_interpretation_abnormal", $this->indent . "If abnormal, interpretation", array("resting_ekg_interpretation{@}=={@}abnormal"), "Required if specified 'Abnormal'");

        $this->addTextElement("qtcb_interval", "QTcB interval*:");
        $this->form->addElement("static", null, $this->indent . "QTcB Abnormal if:");
        $this->form->addElement("static", null, $this->indent . "Male > 450 msec");
        $this->form->addElement("static", null, $this->indent . "Female > 470 msec");
        $this->form->addElement("static", null, $this->indent . "* Compare with the QTcB at inclusion, => Refer to 'safety monitoring' section in the Trial protocol");

        $this->form->addElement("static", null, "5. Blood pressure");
        $this->addTextElement("bp_systolic", $this->indent . "Systolic:");
        $this->addTextElement("bp_diastolic", $this->indent . "Diastolic:");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "bp_normal", $this->indent . "Are the BP values recorded considered to be in the normal range?", $this->yesNo);
        $this->form->addElement("static", null, "Out of range if:");
        $this->form->addElement("static", null, "Systolic blood pressure > 160 mmHg");
        $this->form->addElement("static", null, "Diastolic blood pressure < 100 mmHg");
        $this->form->addElement("static", null, "If out of range: Measure BP again after 5 minute rest.");
        $this->addTextElement("bp_systolic_out_of_range", $this->indent . "Systolic:", array("8_bp_normal{@}=={@}no"), "Required if not in range");
        $this->addTextElement("bp_diastolic_out_of_range", $this->indent . "Diastolic:", array("8_bp_normal{@}=={@}no"), "Required if not in range");
        $this->form->addElement("static", null, $this->indent . "If, the two measures are both out of range, report as an AE.");
        $this->form->addElement("static", null, "Blood pressure readings are to be done at the field site by certified PREVENT-AD staff. Blood pressure readings taken at home are not acceptable for data collection purposes.");

        $this->addTextElement("pulse", "6. Pulse (____/min):");
        $this->form->addElement("select", "pulse_regularity", $this->indent . "Pulse regular / irregular", array(null=>"", "regular"=>"Regular", "irregular"=>"Irregular", "not_answered"=>"Not Answered"));

        $this->addTextElement("weight", "7. Weight (____/Kg):");
        $this->form->addElement("select", "medically_inappropriate", "8. At this point, does the participant have any condition (s) that makes it medically inappropriate to continue the Probucol trial?", $this->yesNo);

        $this->form->addElement("static", null, "Fill up study drug issue and return");

        $this->form->addElement("static", null, "WEEK 1 ONLY");

        $this->form->addElement("static", null, "9. Blood collection");
        $this->form->addElement("select", "fasted_blood_routine", "a) Was fasted blood collected for routine labs at this visit?", $this->yesNo);
        $this->addTextAreaElement("fasted_blood_routine_specify", "If NO: reason:", array("fasted_blood_routine{@}=={@}no"), "Required");
        $this->form->addElement("select", "fasted_blood_research", "b) Was fasted blood collected for Research (Dr. Poirier) at this visit?", $this->yesNo);
        $this->addTextAreaElement("fasted_blood_research_specify", "If NO: reason:", array("fasted_blood_research{@}=={@}no"), "Required");

        $this->form->addElement("static", null, "7. Please note the time the participant took the last dose of Probucol (supposed to be the day before with the heaviest meal)");
        $this->addTextElement("last_dose_day", "Day:");
        $this->addTextElement("last_dose_time", "Time:");

        $this->form->addElement("static", null, "*Please mention that each time they come here fasted we will dose the probucol level in their blood and it's important to take the dose the day before and to note the time in the 'carnet de sante'.");

        $db =& Database::singleton();
        $visitLabel = $db->pselectOne("SELECT Visit_label from session where ID =:id", array('id'=>$_REQUEST['sessionID']));
        if ($visitLabel != 'POIWA01') {
            $this->XINRegisterRule("fasted_blood_routine", array("fasted_blood_routine{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("fasted_blood_research", array("fasted_blood_research{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("last_dose_day", array("last_dose_day{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("last_dose_time", array("last_dose_time{@}=={@}NEVER_REQUIRED"));
        }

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

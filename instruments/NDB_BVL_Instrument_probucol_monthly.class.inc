<?php

class NDB_BVL_Instrument_probucol_monthly extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $sessionID;
    var $timepoint;
    var $scoreLabels = array();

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
        $this->testName = "probucol_monthly";           // test_names.Test_name
        $this->table = 'probucol_monthly';              // name of database table corresponding to instrument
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

        $this->_requiredElements = array('Examiner', 'hospitalized');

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
        if(preg_match("/probucol_monthly(_page[0-9]+)/",$this->page,$matches)){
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
        $this->form->addElement('header', 'instrument_title', "Probucol Monthly");
        $this->form->addElement("static", null, "</br>");


        // automatically adds examiner & date of administration
        $this->_addMetadataFields();
        $this->form->addElement("static", null, "</br>");

    }

    function _page1(){

        $this->form->addElement("header", null, "Probucol Monthy");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "Medical History:");
        $this->form->addElement("select", "hospitalized", "1. Since A, has the participant been hospitalized?", $this->yesNo);
        $this->form->addElement("static", null, "If YES FILL OUT Adverse Event AND/OR Serious Adverse Event FORM");
        $this->form->addElement("select", "medication_changed", "2. Since A, were there changes in the participant's current medication?", $this->yesNo);
        $this->form->addElement("static", null, $this->indent . "<i>If NO go to question 3</i>");
        $this->form->addElement("static", null, $this->indent . "<i>If YES, FILL OUT AE / OR SAE FORM (if required) and/or indicate changes in the CURRENT MEDICATION USE form, using the Reference list of drugs.</i>");

        $this->form->addElement("static", null, "3. Medical questionnaire");
        $this->form->addElement("static", null, $this->indent . "Since last visit, has the participant experienced:");
        $this->form->addElement("static", null, "</br>");

        $db =& Database::singleton();

	$symptoms = array("drug_allergy"=>"Drug allergic reaction/hypersensitivity", "sinusitis"=>"Sinusitis", "smell_loss"=>"Loss of sense of smell", "pruritis"=>"Pruritis", "urticaria"=>"Urticaria", "pigmentation_changes"=>"Pigmentation changes", "erythema_rash"=>"Erythema multiforme/rash/redness/itching", "bruising"=>"Bruising", "petechiae_purpura"=>"Petechiae/purpura", "epistaxis"=>"Epistaxis", "hemoptysis"=>"Hemoptysis", "hematemesis"=>"Hematemesis", "melena"=>"Melena", "rectal_bleeding"=>"Rectal bleeding", "hematochezia"=>"Hematochezia", "vaginal_bleeding"=>"Vaginal bleeding", "hematuria"=>"Hematuria", "anemia"=>"Anemia", "hemorrhage"=>"Hemorrhage", "urinary_reduction"=>"Sustained reduction in urinary output", "incontinence"=>"Incontinence", "shortness_of_breath"=>"Shortness of breath", "peripheral_oedema"=>"Peripheral oedema", "unexplained_weight_gain"=>"Unexplained weight gain", "unexplained_weight_loss"=>"Unexplained weight loss", "acid_reflux_heartburn"=>"Acid reflux / heartburn", "dysphagia"=>"Dysphagia", "dyspepsia"=>"Dyspepsia", "nausea"=>"Nausea", "diarrhea"=>"Diarrhea", "back_pain"=>"Back pain", "tinnitus"=>"Tinnitus", "dizziness_vertigo"=>"Dizziness/vertigo", "insomnia"=>"Insomnia", "headache"=>"Headache", "numbness_tingling"=>"Numbness/tingling", "tremor_shakiness"=>"Tremor/shakiness", "falls"=>"Falls", "heart_palpitations"=>"Heart palpitations", "fainting"=>"Fainting", "lightheadedness"=>"Lightheadedness", "generalized_weakness"=>"Generalized weakness", "other_symptom1"=>"Other symptom #1:", "other_symptom2"=>"Other symptom #2:", "other_symptom3"=>"Other symptom #3:", "other_symptom4"=>"Other symptom #4:", "other_symptom5"=>"Other symptom #5:");

	foreach($symptoms as $s=>$t) {
	    $this->form->addElement("select", $s, $this->indent. $this->indent . $t, array("none"=>"None", "mild"=>"Mild", "moderate"=>"Moderate", "severe"=>"Severe", "new_worsening"=>"New - Worsening if yes check Open AE", "not_answered"=>"Not Answered"));
	    if ($s == "hemorrhage" || preg_match('/other_symptom/', $s))
	        $this->addTextAreaElement("{$s}_specify", $this->indent . $this->indent . $this->indent . "Specify:", array("{$s}{@}!={@}none"), "Specify required");
	}

        $this->form->addElement("static", null, "4. Since A, has the participant:");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "new_symptoms", $this->indent . "A. Experienced new symptom(s)", $this->yesNo);
        $this->form->addElement("select", "new_diagnosed", $this->indent . "B. Been diagnosed with new disease(s)/condition(s)", $this->yesNo);
        $this->form->addElement("select", "existing_worsened", $this->indent . "C. Worsened a pre-existing disease/condition?", $this->yesNo);
        $this->form->addElement("select", "undergone_medical", $this->indent . "D. Undergone a medical procedure (diagnosis or treamtment)?", $this->yesNo);
        $this->addTextAreaElement("undergone_medical_specify", $this->indent . $this->indent . "If yes, specify:", array("undergone_medical{@}=={@}yes"), "If yes, specify");
        $this->form->addElement("static", null, $this->indent . "<i>If YES FILL OUT AE AND/OR SAE FORM</i>");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("select", "medically_inappropriate", "5. At this point, does the participant have any condition (s) that makes it medically inappropriate to continue the Probucol trial?",$this->yesNo);

        $this->form->addElement("static", null, "6. Blood collection:");
        $this->form->addElement("select", "fasted_blood_routine", "a) Was fasted blood collected for routine labs at this visit?", $this->yesNo);
        $this->addTextAreaElement("fasted_blood_routine_specify", "If NO: reason:", array("fasted_blood_routine{@}=={@}no"), "Required");
        $this->form->addElement("select", "fasted_blood_research", "b) Was fasted blood collected for Research (Dr. Poirier) at this visit?", $this->yesNo);
        $this->addTextAreaElement("fasted_blood_research_specify", "If NO: reason:", array("fasted_blood_research{@}=={@}no"), "Required");

        $this->form->addElement("static", null, "7. Please note the time the participant took the last dose of Probucol (supposed to be the day before with the heaviest meal)");
        $this->addTextElement("last_dose_day", "Day:");
        $this->addTextElement("last_dose_time", "Time:");

        $this->form->addElement("static", null, "*Please mention that each time they come here fasted we will dose the probucol level in their blood and it's important to take the dose the day before and to note the time in the 'carnet de sante'.");

        $this->form->addElement("static", null, "8. Urine collection");
        $this->form->addElement("select", "urinalysis_chemstrip", $this->indent . "a) Was urinalysis by Chemstrip done at this visit", $this->yesNo);
        $this->addTextAreaElement("urinalysis_chemstrip_specify", $this->indent . $this->indent . "If NO: reason: ", array("urinalysis_chemstrip{@}=={@}no"), "Required if not collected");
        $this->form->addElement("select", "urinalysis_research", $this->indent . "b) Was urine collected for Research (Dr Poirier) at this visit?", $this->yesNo);
        $this->addTextAreaElement("urinalysis_research_specify", $this->indent . $this->indent . "If NO: reason: ", array("urinalysis_research{@}=={@}no"), "Required if not collected");
        $this->form->addElement("select", "glucose", $this->indent . $this->indent . "Glucose: (check only one)", array(null=>"", "normal"=>"Normal", "50"=>"1+ 50mg/dl", "100"=>"2+ 100mg/dl", "300"=>"3+ 300mg/dl", "1000"=>"4+ 1000mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "protein", $this->indent . $this->indent . "Protein: (check only one)", array(null=>"", "negative"=>"Negative", "30"=>"1+ 30mg/dl", "100"=>"2+ 100mg/dl", "500"=>"3+ 500mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("glucose", array("urinalysis_chemstrip{@}=={@}yes"), "Required if urinalysis done");
        $this->XINRegisterRule("protein", array("urinalysis_chemstrip{@}=={@}yes"), "Required if urinalysis done");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("select", "resting_ekg", "9. Resting EKG done at this visit?", $this->yesNo);
        $this->form->addElement("select", "resting_ekg_yes_location", "If Yes", $this->hereOther);
        $this->XINRegisterRule("resting_ekg_yes_location", array("resting_ekg{@}=={@}yes"), "Required if yes");
        $this->addTextAreaElement("resting_ekg_yes_location_specify", $this->indent . "Specify:", array("resting_ekg_yes_location_specify{@}=={@}NEVER_REQUIRED"));
        $this->addTextAreaElement("resting_ekg_no_reason", $this->indent . "If No: Reason", array("resting_ekg{@}=={@}no"), "Required if specified 'No'");
        $this->form->addElement("select", "resting_ekg_interpretation", $this->indent . "Based on interpretation report, is resting EKG", array(null=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered"));
        $this->addTextAreaElement("resting_ekg_interpretation_abnormal", $this->indent . "If abnormal, interpretation", array("resting_ekg_interpretation{@}=={@}abnormal"), "Required if specified 'Abnormal'");

        $this->addTextElement("qtcb_interval", "QTcB interval*:");
        $this->form->addElement("static", null, $this->indent . "Abnormal if:");
        $this->form->addElement("static", null, $this->indent . "Male > 450 msec");
        $this->form->addElement("static", null, $this->indent . "Female > 470 msec");
        $this->form->addElement("static", null, $this->indent . "* Compare with the QTcB at inclusion, => Refer to 'safety monitoring' section in the Trial protocol");

        $this->form->addElement("static", null, "10. Blood pressure");
        $this->addTextElement("bp_systolic", $this->indent . "systolic:");
        $this->addTextElement("bp_diastolic", $this->indent . "diastolic:");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "bp_normal", $this->indent . "Are the BP values recorded considered to be in the normal range?", $this->yesNo);
        $this->form->addElement("static", null, "Out of range if:");
        $this->form->addElement("static", null, "Systolic blood pressure > 160 mmHg");
        $this->form->addElement("static", null, "Diastolic blood pressure < 100 mmHg");
        $this->form->addElement("static", null, "If out of range: Measure BP again after 5 minute rest.");
        $this->addTextElement("bp_systolic_out_of_range", $this->indent . "systolic:", array("8_bp_normal{@}=={@}no"), "Required if not in range");
        $this->addTextElement("bp_diastolic_out_of_range", $this->indent . "diastolic:", array("8_bp_normal{@}=={@}no"), "Required if not in range");
        $this->form->addElement("static", null, $this->indent . "If, the two measures are both out of range, report as an AE.");
        $this->form->addElement("static", null, "Blood pressure readings are to be done at the field site by certified PREVENT-AD staff. Blood pressure readings taken at home are not acceptable for data collection purposes.");

        $this->addTextElement("pulse", "11. Pulse (____/min):");
        $this->form->addElement("select", "pulse_regularity", $this->indent . "regular / irregular", array(null=>"", "regular"=>"Regular", "irregular"=>"Irregular", "not_answered"=>"Not Answered"));
        $this->addTextElement("weight", "12. Weight (____/Kg):");

        $this->form->addElement("static", null, "FILL UP STUDY DRUG Issue and Return");

        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("select", "physical", "13. Was a physical examination completed at this visit?", $this->yesNo);
        $this->addTextAreaElement("physical_no_reason", $this->indent . "If no, reason:", array("physical{@}=={@}no"), "Required if specified 'no'");
        $this->form->addElement("static", null, $this->indent . "If yes, please check boxes that applies. If there are abnormalities during the physical examination, specify.:");
        $this->form->addElement("static", null, "</br>");
        $physical = array("general_appearance"=>"General appearance (hygiene, mobility, cooperation, behavior, speech quality, mood, affect)", "head_neck"=>"Head and neck (inspection, lymph nodes, thyroid)", "heart"=>"Heart (Rate, rhythm, murmur, pulses)");

        foreach ($physical as $field=>$value)
        {
            $this->form->addElement("select", "$field", $this->indent . "$value:", array(null=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered"));
            $this->XINRegisterRule("{$field}", array("physical{@}=={@}yes"), "Required if physical was done");
            $this->addTextAreaElement("{$field}_abnormal", $this->indent . $this->indent . "If abnormal, specify:", array("$field{@}=={@}abnormal"), "Required if specified 'abnormal'");
        }

        $this->form->addElement("static", null, "NEUROLOGICAL EXAMINATION");

	$normAbnorm = array(null=>"", "1_normal"=>"1 Normal", "2_abnormal"=>"2 Abnormal", "not_answered"=>"Not Answered");

	$cranial_nerves = array("II"=>"II", "perral"=>"Perral", "visual_fields"=>"Visual fields", "III_IV_VI"=>"III IV VI", "EOM"=>"EOM's", "nystagmus"=>"Nystagmus", "V"=>"V", "VII"=>"VII", "VIII"=>"VIII", "IX_X"=>"IX X", "XI"=>"XI", "XII"=>"XII");
	$this->form->addElement("static", null, "<b>1. Cranial nerves</b>");

	foreach ($cranial_nerves as $field=>$value) {
		$this->form->addElement("select", "cranial_$field", $this->indent . "$value:", $normAbnorm);
		$this->addTextAreaElement("cranial_{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("cranial_$field{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
	}

	$this->form->addElement("static", null, "<b>2. Motor</b>");
	$motor = array("motor_arms_proximal"=>"Arms - proximal:", "motor_arms_distal"=>"Arms - distal:", "motor_legs_proximal"=>"Legs - proximal:", "motor_legs_distal"=>"Legs - distal:", "motor_tone"=>"Tone:", "motor_bulk"=>"Bulk:");
	foreach ($motor as $field => $value) {
		$this->form->addElement("select", "$field", $this->indent . "$value", $normAbnorm);
		$this->addTextAreaElement("{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("$field{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
	}

	$sensory = array("pinprick"=>"Pinprick", "fine_touch"=>"Fine touch", "position"=>"Position", "vibration"=>"Vibration");
	$this->form->addElement("static", null, "<b>3. Sensory</b>");

	foreach ($sensory as $field=>$value) {
		$this->form->addElement("select", "sensory_$field", $this->indent . "$value:", $normAbnorm);
		$this->addTextAreaElement("sensory_{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("sensory_$field{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
	}

	$this->form->addElement("static", null, "<b>4. Cerebellar</b>");
	$this->form->addElement("select", "cerebellar_finger_nose", $this->indent . "Finger to nose:", $normAbnorm);
	$this->addTextAreaElement("cerebellar_finger_nose_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("cerebellar_finger_nose{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
	$this->form->addElement("select", "cerebellar_heel_shin", $this->indent . "Heel to shin:", $normAbnorm);
	$this->addTextAreaElement("cerebellar_heel_shin_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("cerebellar_heel_shin{@}=={@}2_abnormal"), "Required if specified 'abnormal'");

	$this->form->addElement("static", null, "<b>5. Frontal Lobe</b>");
	$frontal_lobe = array("suck"=>"Suck", "snout"=>"Snout", "grasp"=>"Grasp", "palmo_mental"=>"Palmo mental", "glabellar"=>"Glabellar");
	foreach ($frontal_lobe as $field=>$value) {
		$this->form->addElement("select", "frontal_lobe_$field", $this->indent . "$value:", $normAbnorm);
		$this->addTextAreaElement("frontal_lobe_{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("frontal_lobe_$field{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
	}

	$this->form->addElement("static", null, "<b>6. Gait</b>");
	$this->form->addElement("select", "gait_standard", $this->indent . "Standard:", $normAbnorm);
	$this->addTextAreaElement("gait_standard_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("gait_standard{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
	$this->form->addElement("select", "gait_tandem", $this->indent . "Tandem:", $normAbnorm);
	$this->addTextAreaElement("gait_tandem_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("gait_tandem{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
	$this->form->addElement("select", "gait_rhomberg", $this->indent . "Rhomberg:", $normAbnorm);
	$this->addTextAreaElement("gait_rhomberg_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("gait_rhomberg{@}=={@}2_abnormal"), "Required if specified 'abnormal'");

        $this->form->addElement("static", null, "</br>");
        $noAb = array(null=>"", "1_normal"=>"1 Normal", "2_abnormal"=>"2 Abnormal", "not_answered"=>"Not Answered");
        $normAbnorm = array(null=>"", "0"=>"0 Absent", "1"=>"1+ Low amplitude", "2"=>"2+ Normal", "3"=>"3+ Brisk", "4"=>"4+ Clonus", "not_answered"=>"Not Answered");
	$this->form->addElement("static", null, "<b>7. Reflex</b>");

	$bodyPart = array("biceps_right"=>"Biceps - right", "biceps_left"=>"Biceps - left", "triceps_right"=>"Triceps - right", "triiceps_left"=>"Triceps - left", "brachioradialis_right"=>"Brachioradialis - right", "brachioradialis_left"=>"Brachioradialis - left", "knee_right"=>"Knee - right", "knee_left"=>"Knee - left", "ankle_right"=>"Ankle - right", "ankle_left"=>"Ankle - left", "plantar_response_right"=>"Plantar response- right", "plantar_response_left"=>"Plantar response - left");
	foreach($bodyPart as $field=>$value) {
                $this->form->addElement("select", "{$field}_normality", $this->indent . "$value:" . " (1/2)", $noAb);
		$this->form->addElement("select", "$field", $this->indent . "$value:" . " (0/1/2/3/4)", $normAbnorm);
		$this->addTextAreaElement("{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("{$field}_abnormalities{@}=={@}NEVER_REQUIRED"));
                if ("$field" == "plantar_response_left" || "$field" == "plantar_response_right") {
                        $this->XINRegisterRule("$field", array("$field{@}=={@}NEVER_REQUIRED"));
                }
	}

        $this->addTextAreaElement("comments", "Other comments:");
        $this->XINRegisterRule("comments", array("comments{@}=={@}NEVER_REQUIRED"));

        $db =& Database::singleton();
        $visitLabel = $db->pselectOne("SELECT Visit_label from session where ID =:id", array('id'=>$_REQUEST['sessionID']));
        if ($visitLabel == 'POIMA02') {
            $this->XINRegisterRule("fasted_blood_routine", array("fasted_blood_routine{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("fasted_blood_research", array("fasted_blood_research{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("last_dose_day", array("last_dose_day{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("last_dose_time", array("last_dose_time{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("urinalysis_chemstrip", array("urinalysis_chemstrip{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("urinalysis_research", array("urinalysis_research{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("resting_ekg", array("resting_ekg{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("resting_ekg_interpretation", array("resting_ekg_interpretation{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("qtcb_interval", array("qtcb_interval{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("bp_systolic", array("bp_systolic{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("bp_diastolic", array("bp_diastolic{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("bp_normal", array("bp_normal{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("pulse", array("pulse{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("pulse_regularity", array("pulse_regularity{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("weight", array("weight{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("physical", array("physical{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_II", array("cranial_II{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_perral", array("cranial_perral{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_visual_fields", array("cranial_visual_fields{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_III_IV_VI", array("cranial_III_IV_VI{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_EOM", array("cranial_EOM{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_nystagmus", array("cranial_nystagmus{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_V", array("cranial_V{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_VII", array("cranial_VII{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_VIII", array("cranial_VIII{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_IX_X", array("cranial_IX_X{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_XI", array("cranial_XI{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_XII", array("cranial_XII{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("motor_arms_proximal", array("motor_arms_proximal{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("motor_arms_distal", array("motor_arms_distal{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("motor_legs_proximal", array("motor_legs_proximal{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("motor_legs_distal", array("motor_legs_distal{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("motor_tone", array("motor_tone{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("motor_bulk", array("motor_bulk{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("sensory_pinprick", array("sensory_pinprick{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("sensory_fine_touch", array("sensory_fine_touch{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("sensory_position", array("sensory_position{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("sensory_vibration", array("sensory_vibration{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cerebellar_finger_nose", array("cerebellar_finger_nose{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cerebellar_heel_shin", array("cerebellar_heel_shin{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("frontal_lobe_suck", array("frontal_lobe_suck{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("frontal_lobe_snout", array("frontal_lobe_snout{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("frontal_lobe_grasp", array("frontal_lobe_grasp{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("frontal_lobe_palmo_mental", array("frontal_lobe_palmo_mental{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("frontal_lobe_glabellar", array("frontal_lobe_glabellar{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("gait_standard", array("gait_standard{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("gait_tandem", array("gait_tandem{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("gait_rhomberg", array("gait_rhomberg{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("biceps_right_normality", array("biceps_right_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("biceps_right", array("biceps_right{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("biceps_left_normality", array("biceps_left_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("biceps_left", array("biceps_left{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("triceps_right_normality", array("triceps_right_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("triceps_right", array("triceps_right{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("triiceps_left_normality", array("triiceps_left_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("triiceps_left", array("triiceps_left{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("brachioradialis_right_normality", array("brachioradialis_right_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("brachioradialis_right", array("brachioradialis_right{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("brachioradialis_left_normality", array("brachioradialis_left_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("brachioradialis_left", array("brachioradialis_left{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("knee_right_normality", array("knee_right_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("knee_right", array("knee_right{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("knee_left_normality", array("knee_left_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("knee_left", array("knee_left{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("ankle_right_normality", array("ankle_right_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("ankle_right", array("ankle_right{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("ankle_left_normality", array("ankle_left_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("ankle_left", array("ankle_left{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("plantar_response_right_normality", array("plantar_response_right_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("plantar_response_left_normality", array("plantar_response_left_normality{@}=={@}NEVER_REQUIRED"));
        } elseif ($visitLabel == 'POIMA03') {
            $this->XINRegisterRule("physical", array("physical{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_II", array("cranial_II{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_perral", array("cranial_perral{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_visual_fields", array("cranial_visual_fields{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_III_IV_VI", array("cranial_III_IV_VI{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_EOM", array("cranial_EOM{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_nystagmus", array("cranial_nystagmus{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_V", array("cranial_V{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_VII", array("cranial_VII{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_VIII", array("cranial_VIII{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_IX_X", array("cranial_IX_X{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_XI", array("cranial_XI{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cranial_XII", array("cranial_XII{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("motor_arms_proximal", array("motor_arms_proximal{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("motor_arms_distal", array("motor_arms_distal{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("motor_legs_proximal", array("motor_legs_proximal{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("motor_legs_distal", array("motor_legs_distal{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("motor_tone", array("motor_tone{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("motor_bulk", array("motor_bulk{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("sensory_pinprick", array("sensory_pinprick{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("sensory_fine_touch", array("sensory_fine_touch{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("sensory_position", array("sensory_position{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("sensory_vibration", array("sensory_vibration{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cerebellar_finger_nose", array("cerebellar_finger_nose{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("cerebellar_heel_shin", array("cerebellar_heel_shin{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("frontal_lobe_suck", array("frontal_lobe_suck{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("frontal_lobe_snout", array("frontal_lobe_snout{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("frontal_lobe_grasp", array("frontal_lobe_grasp{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("frontal_lobe_palmo_mental", array("frontal_lobe_palmo_mental{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("frontal_lobe_glabellar", array("frontal_lobe_glabellar{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("gait_standard", array("gait_standard{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("gait_tandem", array("gait_tandem{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("gait_rhomberg", array("gait_rhomberg{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("biceps_right_normality", array("biceps_right_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("biceps_right", array("biceps_right{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("biceps_left_normality", array("biceps_left_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("biceps_left", array("biceps_left{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("triceps_right_normality", array("triceps_right_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("triceps_right", array("triceps_right{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("triiceps_left_normality", array("triiceps_left_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("triiceps_left", array("triiceps_left{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("brachioradialis_right_normality", array("brachioradialis_right_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("brachioradialis_right", array("brachioradialis_right{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("brachioradialis_left_normality", array("brachioradialis_left_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("brachioradialis_left", array("brachioradialis_left{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("knee_right_normality", array("knee_right_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("knee_right", array("knee_right{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("knee_left_normality", array("knee_left_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("knee_left", array("knee_left{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("ankle_right_normality", array("ankle_right_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("ankle_right", array("ankle_right{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("ankle_left_normality", array("ankle_left_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("ankle_left", array("ankle_left{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("plantar_response_right_normality", array("plantar_response_right_normality{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("plantar_response_left_normality", array("plantar_response_left_normality{@}=={@}NEVER_REQUIRED"));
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

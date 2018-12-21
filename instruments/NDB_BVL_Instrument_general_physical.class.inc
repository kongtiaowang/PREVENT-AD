<?php

class NDB_BVL_Instrument_general_physical extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
    var $hereOther = array(null=>"", "here"=>"Here", "other"=>"Other", "not_answered"=>"Not Answered");

//    var	$scoreLabels = array("9_drug_reaction", "9_sinusitis", "9_loss_smell", "9_pruritis", "9_urticaria", "9_pigmentation_changes", "9_erythema_rash", "9_bruising", "9_petechiae_purpura", "9_epistaxis", "9_hemoptysis", "9_hematemesis", "9_melena", "9_rectal_bleeding", "9_hematochezia", "9_vaginal_bleeding", "9_hematuria", "9_anemia", "9_hemorrhage", "9_urinary_output_reduction", "9_incontinence", "9_shortness_breath", "9_peripheral_oedema", "9_weight_gain", "9_weight_loss", "9_dysphagia", "9_dyspepsia", "9_nausea", "9_acid_reflux", "9_abdominal_pain", "9_stomatitis_pharyngitis", "9_vomiting", "9_diarrhea", "9_costovertebral_tenderness", "9_lower_back_pain", "9_tinnitus", "9_dizziness_vertigo", "9_insomnia", "9_headache", "9_numbness", "9_tremor", "9_falls", "9_fainting", "9_other_1");

	/*
	INSERT INTO test_names VALUES ('', 'general_physical', 'Demographics', '0', '1');

	INSERT INTO instrument_subtests VALUES('', 'general_physical', 'general_physical_page1', 'Exclusionary Factors', 1);
	INSERT INTO instrument_subtests VALUES('', 'general_physical', 'general_physical_page2', 'Medical History or MRI/Sedation', 2);

	INSERT INTO test_battery VALUES ('', 'general_physical', '150', '210', 'Y', 'Screening', '1');
	INSERT INTO test_battery VALUES ('', 'general_physical', '300', '420', 'Y', 'Screening', '2');
	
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
		$this->page = $page;            // page label (number or
		// string - used by
		// user-defined child classes)

		// set the object properties
		$this->testName = "general_physical";           // test_names.Test_name
		$this->table = 'general_physical';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array("");

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '2_blood_pressure_range', '10_physical_exam', 'cranial_II');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate'); 
		
                $config =& NDB_Config::singleton();
                $this->dateOptions = array(
                'language' => 'en',
                'format'   => 'YMd',
                'minYear'  => $config->getSetting('startYear'),
                'maxYear'  => $config->getSetting('endYear'),
                'addEmptyOption' => true,
                'emptyOptionValue' => null
                );

	  //   $this->localDefaults = array_merge($this->localDefaults, array("family_member_header"=>"Family member:", "age_death_header"=>"Age at death:", "cause_death_header"=>"Cause of death:", "memory_problems_header"=>"Memory problems:", "health_concerns_header"=>"Health concerns"));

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
		if(preg_match("/general_physical(_page[0-9]+)/",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "General Physical Assessment");
        	$this->form->addElement("static", null, "</br>");

                $config =& NDB_Config::singleton();
                $this->dateOptions = array(
                'language' => 'en',
                'format'   => 'YMd',
                'minYear'  => $config->getSetting('startYear'),
                'maxYear'  => $config->getSetting('endYear'),
                'addEmptyOption' => true,
                'emptyOptionValue' => null
                );


		// automatically adds examiner & date of administration
		$this->_addMetadataFields();
        	$this->form->addElement("static", null, "</br>");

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

        	$this->form->addElement("header", null, "General Physical Assessment 1");
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
		$this->addTextAreaElement("1_blood_pressure", "1. Blood pressure: ");
		$this->form->addElement("select", "2_blood_pressure_range", "2. Are the values recorded for BP considered in the normal range?", $this->yesNo); 
		$this->form->addElement("static", null, $this->indent . "<i>Out of range if: Systolic BP > 160mmHg, Diastolic BP > 100</i>");
		$this->form->addElement("static", null, $this->indent . "<b>If no, not eligible at the moment. Stop.</b>");
                $this->addTextAreaElement("blood_pressure_out_of_range", "If out of range: Measure BP again after 5 minute rest.", array("2_blood_pressure_range{@}!={@}yes"), "Required if wasn't normal");
                $db =& Database::singleton();
                $visitLabel = $db->pselectOne("SELECT Visit_label from session where ID =:id", array('id'=>$_REQUEST['sessionID']));
                if ($visitLabel != 'POIEP00') {
                    $this->XINRegisterRule("blood_pressure_out_of_range", array("blood_pressure_out_of_range{@}=={@}NEVER_REQUIRED"));
                }
		$this->addTextElement("3_pulse", "3. Pulse:");
		$this->form->addElement("select", "3_pulse_regularity", $this->indent . "Regular/Irregular:", array(null=>NULL, "regular"=>"Regular", "irregular"=>"Irregular", "not_answered"=>"Not Answered"));

                $this->form->addElement("textarea", "4_weight", "4. Weight:", array('cols'=>25, 'rows'=>4));
                $this->form->addElement("select","4_weight_units", $this->indent . "Units", array(null=>"", "kg"=>"Kg", "not_answered"=>"Not Answered"));
                $this->form->addElement("textarea", "5_height", "5. Height:", array('cols'=>25, 'rows'=>4));
                $this->form->addElement("select","5_height_units", $this->indent . "Units", array(null=>"", "cm"=>"Cm", "not_answered"=>"Not Answered")); 
                $this->XINRegisterRule("4_weight", array("4_weight_units{@}=={@}kg"), "Weight and units are both required", "4_weight");
                $this->XINRegisterRule("5_height", array("5_height_units{@}=={@}cm"), "Height and units are both required", "5_height");

                if ($visitLabel == 'POIEP00') {
		    $this->form->addElement("select", "6_blood_collection", "6. Blood collection: Was blood collected for routine labs?", $this->yesNo);
                } else {
                    $this->form->addElement("select", "6_blood_collection", "6. Blood collection: Was blood collected for eligibility screening visit?", $this->yesNo);
                }
		$this->addTextAreaElement("6_blood_collection_reason", $this->indent . "If no, reason:", array("6_blood_collection{@}=={@}no"), "Required if specified 'no'");

		$this->form->addElement("select", "7_urinalysis", "7. Urinalysis by Chemstrip: Was a urine specimen collected at the visit?", $this->yesNo);
		$this->addTextAreaElement("7_urinalysis_reason", $this->indent . "If no, reason:", array("7_urinalysis{@}=={@}no"), "Required if specified 'no'");
		$this->form->addElement("select", "7_glucose", $this->indent . "Glucose:", array(null=>"", "normal"=>"Normal", "50"=>"50mg/dl", "100"=>"100mg/dl", "250"=>"250mg/dl", "500"=>"500mg/dl", "1000"=>"1000mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "7_protein", $this->indent . "Protein:", array(null=>"", "negative"=>"Negative", "30"=>"+30mg/dl", "100"=>"+100mg/dl", "500"=>"+500mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));

                $this->form->addElement("select", "urine_other_abnormalities", "Other abnormalities detected in urine?", $this->yesNo);
                if ($visitLabel != 'POIEP00') {
                    $this->XINRegisterRule("urine_other_abnormalities", array("urine_other_abnormalities{@}=={@}NEVER_REQUIRED"));
                }
                $this->addTextAreaElement("urine_other_abnormalities_specify", $this->indent . "If yes:", array("urine_other_abnormalities{@}=={@}yes"), "Required if specified 'yes'");

		$this->form->addElement("select", "8_resting_ekg", "8. Resting EKG done at this visit?", $this->yesNo);
                $this->form->addElement("select", "resting_ekg_yes_location", "If Yes", $this->hereOther);
                $this->XINRegisterRule("resting_ekg_yes_location", array("8_resting_ekg{@}=={@}yes"), "Required if yes");
                $this->addTextAreaElement("resting_ekg_yes_location_specify", $this->indent . "Specify:", array("resting_ekg_yes_location_specify{@}=={@}NEVER_REQUIRED"));
                $this->addTextAreaElement("resting_ekg_no_location_reason", $this->indent . "If No: Reason", array("8_resting_ekg{@}=={@}no"), "Required if specified 'No'");
                $this->form->addElement("select", "resting_ekg_interpretation", $this->indent . "Based on interpretation report, is resting EKG", array(null=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered"));
                $this->XINRegisterRule("resting_ekg_interpretation", array("8_resting_ekg{@}=={@}no"), "Required if no");
                $this->addTextAreaElement("resting_ekg_interpretation_abnormal", $this->indent . "If abnormal, interpretation", array("resting_ekg_interpretation{@}=={@}abnormal"), "Required if specified 'Abnormal'");
                if ($visitLabel != 'POIEP00') {
                    $this->XINRegisterRule("resting_ekg_yes_location", array("resting_ekg_yes_location{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("resting_ekg_interpretation", array("resting_ekg_interpretation{@}=={@}NEVER_REQUIRED"));
                }

                $this->addTextElement("el_qtcb_interval", "EL: QTcB interval:");
                $this->form->addElement("static", null, "TO ENTER AFTER BL VISIT:");
                $this->addTextElement("bl_qtcb_interval", "BL: QTcB interval:");
                $this->form->addElement("static", null, "Reference for future lectures");
                $this->addTextElement("el_bl_average_qtcb_interval", "AVERAGE (EL+BL/2) = mean QTcB interval:");
                $this->form->addElement("static", null, $this->indent . "QTcB Abnormal if:");
                $this->form->addElement("static", null, $this->indent . "Male > 450 msec");
                $this->form->addElement("static", null, $this->indent . "Female > 470 msec");
                if ($visitLabel != 'POIEP00') {
                    $this->XINRegisterRule("el_qtcb_interval", array("el_qtcb_interval{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("bl_qtcb_interval", array("bl_qtcb_interval{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("el_bl_average_qtcb_interval", array("el_bl_average_qtcb_interval{@}=={@}NEVER_REQUIRED"));
                }

//		$this->addTextAreaElement("8_resting_ekg_specify", $this->indent . "If abnormal, specify:", array("8_resting_ekg{@}=={@}abnormal"), "Required if you specified 'abnormal'");
                if ($visitLabel == 'POIEP00') {
                    $this->form->addElement("static", null, "If the participant is currently experiencing any of the following symptoms or has experienced them regularly in the past please check the boxes that apply (only one in each sub item(");
                } else {
                    $this->form->addElement("static", null, "9. Does the participant currently have or has the participant had in the past 28 days, any of the following symptoms?");
                }
		$this->form->addElement("select", "9_no_symptoms", " </br><i> Check only one in each sub-item. If the answer for all items is 'None' specify here:</i>", array(null=>"", "none"=>"None of the below", "not_answered"=>"Not Answered"));
		$this->XINRegisterRule("9_no_symptoms", array("9_no_symptoms{@}=={@}NEVER_REQUIRED"));
		$this->form->addElement("static", null, "</br>");

		$symptoms = array("drug_reaction"=>"Drug allergic reaction/hypersensitivity", "sinusitis"=>"Sinusitis", "loss_smell"=>"Loss of sense of smell", "pruritis"=>"Pruritis", "urticaria"=>"Urticaria", "pigmentation_changes"=>"Pigmentation changes", "erythema_rash"=>"Erythema multiforme/rash/redness/itching", "bruising"=>"Bruising", "petechiae_purpura"=>"Petechiae/purpura", "epistaxis"=>"Epistaxis", "hemoptysis"=>"Hemoptysis", "hematemesis"=>"Hematemesis", "melena"=>"Melena", "rectal_bleeding"=>"Rectal bleeding", "hematochezia"=>"Hematochezia", "vaginal_bleeding"=>"Vaginal bleeding", "hematuria"=>"Hematuria", "anemia"=>"Anemia", "hemorrhage"=>"Hemorrhage", "urinary_output_reduction"=>"Sustained reduction in urinary output", "incontinence"=>"Incontinence", "shortness_breath"=>"Shortness of breath", "peripheral_oedema"=>"Peripheral oedema", "weight_gain"=>"Unexplained weight gain", "weight_loss"=>"Unexplained weight loss", "acid_reflux_heartburn"=>"Acid reflux / heartburn", "dysphagia"=>"Dysphagia", "dyspepsia"=>"Dyspepsia", "nausea"=>"Nausea", "abdominal_pain"=>"Other abdominal pain", "stomatitis_pharyngitis"=>"Stomatitis/pharyngitis", "vomiting"=>"Vomiting", "diarrhea"=>"Diarrhea", "costovertebral_tenderness"=>"Costovertebral angle tenderness in back", "back_pain"=>"Back pain", "tinnitus"=>"Tinnitus", "dizziness_vertigo"=>"Dizziness/vertigo", "insomnia"=>"Insomnia", "headache"=>"Headache", "numbness"=>"Numbness/tingling", "tremor"=>"Tremor/shakiness", "falls"=>"Falls", "heart_palpitations"=>"Heart Palpitations", "lightheadedness"=>"Lightheadedness", "fainting"=>"Fainting", "generalized_weakness"=>"Generalized weakness");

		foreach ($symptoms as $field=>$value)
		{
			$this->form->addElement("select", "9_$field", $this->indent . "$value:", array(null=>"", "none"=>"None", "mild"=>"Mild", "moderate"=>"Moderate", "severe"=>"Severe", "not_answered"=>"Not Answered"));
			$this->XINRegisterRule("9_$field", array("9_no_symptoms{@}=={@}|not_answered"), "Required");
		//	elseif ($q9 == 'none')
		//		$db->update($this->table, array("9_$field"=>'none'), array("CommentID"=>$this->commentID));	

		}

                if (strpos($visitLabel, 'POI') !== false) {
                    $this->XINRegisterRule("9_abdominal_pain", array("9_abdominal_pain{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("9_costovertebral_tenderness", array("9_costovertebral_tenderness{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("9_stomatitis_pharyngitis", array("9_stomatitis_pharyngitis{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("9_vomiting", array("9_vomiting{@}=={@}NEVER_REQUIRED"));
                } else {
                    $this->XINRegisterRule("9_acid_reflux_heartburn", array("9_acid_reflux_heartburn{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("9_heart_palpitations", array("9_heart_palpitations{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("9_lightheadedness", array("9_heart_palpitations{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("9_generalized_weakness", array("9_generalized_weakness{@}=={@}NEVER_REQUIRED"));
                }

                //'9_other_%' fields
                $this->form->addElement("select", "9_other_1", $this->indent . "Other symptom #1", array(null=>"", "none"=>"None", "mild"=>"Mild", "moderate"=>"Moderate", "severe"=>"Severe", "not_answered"=>"Not Answered"));
                $this->XINRegisterRule("9_other_1", array("9_no_symptoms{@}=={@}|not_answered"), "Required");
                $this->XINRegisterRule("9_other_1", array("9_other_1{@}=={@}NEVER_REQUIRED"));
                $this->addTextAreaElement("9_other_1_specify", $this->indent . "Other symptom #1 (specify):", array("9_other_1{@}=={@}mild|moderate|severe"), "Required if had another symptom");

                $this->form->addElement("select", "9_other_2", $this->indent . "Other symptom #2", array(null=>"", "none"=>"None", "mild"=>"Mild", "moderate"=>"Moderate", "severe"=>"Severe", "not_answered"=>"Not Answered"));
                $this->XINRegisterRule("9_other_2", array("9_no_symptoms{@}=={@}|not_answered"), "Required");
                $this->XINRegisterRule("9_other_2", array("9_other_2{@}=={@}NEVER_REQUIRED"));
                $this->addTextAreaElement("9_other_2_specify", $this->indent . "Other symptom #2 (specify):", array("9_other_2{@}=={@}mild|moderate|severe"), "Required if had another symptom");

                $this->form->addElement("select", "9_other_3", $this->indent . "Other symptom #3", array(null=>"", "none"=>"None", "mild"=>"Mild", "moderate"=>"Moderate", "severe"=>"Severe", "not_answered"=>"Not Answered"));
                $this->XINRegisterRule("9_other_3", array("9_no_symptoms{@}=={@}|not_answered"), "Required");
                $this->XINRegisterRule("9_other_3", array("9_other_3{@}=={@}NEVER_REQUIRED"));
                $this->addTextAreaElement("9_other_3_specify", $this->indent . "Other symptom #3 (specify):", array("9_other_3{@}=={@}mild|moderate|severe"), "Required if had another symptom");

                $this->form->addElement("select", "9_other_4", $this->indent . "Other symptom #4", array(null=>"", "none"=>"None", "mild"=>"Mild", "moderate"=>"Moderate", "severe"=>"Severe", "not_answered"=>"Not Answered"));
                $this->XINRegisterRule("9_other_4", array("9_no_symptoms{@}=={@}|not_answered"), "Required");
                $this->XINRegisterRule("9_other_4", array("9_other_4{@}=={@}NEVER_REQUIRED"));
                $this->addTextAreaElement("9_other_4_specify", $this->indent . "Other symptom #4 (specify):", array("9_other_4{@}=={@}mild|moderate|severe"), "Required if had another symptom");

                $this->form->addElement("select", "9_other_5", $this->indent . "Other symptom #5", array(null=>"", "none"=>"None", "mild"=>"Mild", "moderate"=>"Moderate", "severe"=>"Severe", "not_answered"=>"Not Answered"));
                $this->XINRegisterRule("9_other_5", array("9_no_symptoms{@}=={@}|not_answered"), "Required");
                $this->XINRegisterRule("9_other_5", array("9_other_5{@}=={@}NEVER_REQUIRED"));
                $this->addTextAreaElement("9_other_5_specify", $this->indent . "Other symptom #5 (specify):", array("9_other_5{@}=={@}mild|moderate|severe"), "Required if had another symptom");

                $this->form->addElement("select", "9_other_6", $this->indent . "Other symptom #6", array(null=>"", "none"=>"None", "mild"=>"Mild", "moderate"=>"Moderate", "severe"=>"Severe", "not_answered"=>"Not Answered"));
                $this->XINRegisterRule("9_other_6", array("9_no_symptoms{@}=={@}|not_answered"), "Required");
                $this->XINRegisterRule("9_other_6", array("9_other_6{@}=={@}NEVER_REQUIRED"));
                $this->addTextAreaElement("9_other_6_specify", $this->indent . "Other symptom #6 (specify):", array("9_other_6{@}=={@}mild|moderate|severe"), "Required if had another symptom");


                $symptoms = $symptoms + array("other_1"=>"other_1","other_2"=>"other_2","other_3"=>"other_3","other_4"=>"other_4","other_5"=>"other_5","other_6"=>"other_6");
                $db = Database::singleton();
		$q9 = $db->pselectOne("SELECT 9_no_symptoms from $this->table where CommentID = '$this->commentID'", array());
		if ($q9 == 'none')
		{
			foreach ($symptoms as $field=>$value)
			{	
				$q9_symptoms = $db->pselectOne("SELECT 9_$field from $this->table where CommentID = '$this->commentID'", array());
				if ($q9_symptoms == "")
					$db->update($this->table, array("9_$field"=>'none'), array("CommentID"=>$this->commentID));
			}	
		}

                $this->form->addElement("static", "bmi", "<b>BMI</b>");

                $this->form->addElement("static", null, "</br>");

                $this->form->addElement("static", "CAIDE_age_subscore", "CAIDE_age_subscore");
                $this->form->addElement("static", "CAIDE_education_subscore", "CAIDE_education_subscore");
                $this->form->addElement("static", "CAIDE_sex_subscore", "CAIDE_sex_subscore");
                $this->form->addElement("static", "CAIDE_systolic_bp_subscore", "CAIDE_systolic_bp_subscore");
                $this->form->addElement("static", "CAIDE_BMI_subscore", "CAIDE_BMI_subscore");
                $this->form->addElement("static", "CAIDE_cholesterol_subscore", "CAIDE_cholesterol_subscore");
                $this->form->addElement("static", "CAIDE_activity_subscore", "CAIDE_activity_subscore");
                $this->form->addElement("static", "CAIDE_APOE_4_subscore", "CAIDE_APOE_4_subscore");
                $this->form->addElement("static", "CAIDE", "CAIDE");

                $this->form->addElement("static", null, "</br>");

	}


	function _page2()
	{
        	$this->form->addElement("header", null, "General Physical Assessment 2");
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");


		$this->form->addElement("select", "10_physical_exam", "10. Physical examination: was a physical examination completed at this visit?", $this->yesNo);
		$this->addTextAreaElement("10_no_reason", $this->indent . $this->indent . "If no, reason:", array("10_physical_exam{@}=={@}no"), "Required if specified 'no'");
		$this->addTextAreaElement("10_yes_summary",  $this->indent . $this->indent . "If yes, summary:", array("10_physical_exam{@}=={@}yes"), "Required if specified 'yes'");
	
		$physical = array("general_appearance"=>"General appearance (hygiene, mobility, cooperation, speech quality, mood)", "skin"=>"Skin (rashed, lesion, colour, scars)", "eyes"=>"Eyes (vision test result, visual aids)", "ears"=>"Ears (hearing aids, otoscopic exam)", "mouth"=>"Mouth (dentures, tongue, gum hygiene)", "head_neck"=>"Head and neck (inspection, lymph nodes, thyroid)", "heart"=>"Heart (rate, rhythm, murmur, pulses)", "lung"=>"Lung (auscultation, rales, wheezes, rhonchies)", "abdomen"=>"Abdomen (inspection, bowel sounds, tenderness, liver, mass)", "musculoskeletal"=>"Musculoskeletal (edema, deformities, colour, varicosities, strength, mass)");

		foreach ($physical as $field=>$value)
		{

			$this->form->addElement("select", "10_$field", $this->indent . "$value:", array(null=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered"));
			$this->addTextAreaElement("10_{$field}_abnormal", $this->indent . $this->indent . "If abnormal, specify:", array("10_$field{@}=={@}abnormal"), "Required if specified 'abnormal'");
                        if ("$field" != "general_appearance" && "$field" != "head_neck" && "$field" != "heart") {
                            $this->XINRegisterRule("10_$field", array("10_$field{@}=={@}NEVER_REQUIRED"));
                        }
		}

	
		$this->form->addElement("select", "11_rectal_exam", "11. Was a rectal examination done at this visit?", $this->yesNo);
		$this->form->addElement("select", "12_genital_exam", "12. Was a genital examination done at this visit?", $this->yesNo);
		$this->form->addElement("select", "13_exclusionary_conditions", "13. At this point, does the participant have any condition (s) that makes it medically inappropriate to enrol in the PREVENT-AD program?", $this->yesNo);
                $db =& Database::singleton();
                $visitLabel = $db->pselectOne("SELECT Visit_label from session where ID =:id", array('id'=>$_REQUEST['sessionID']));
                if ($visitLabel == 'POIEP00') {
                    $this->XINRegisterRule("10_yes_summary", array("10_yes_summary{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("11_rectal_exam", array("11_rectal_exam{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("12_genital_exam", array("12_genital_exam{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("13_exclusionary_conditions", array("13_exclusionary_conditions{@}=={@}NEVER_REQUIRED"));
                }
        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", null, $this->indent . "<b>If yes, stop.</b>");
        	$this->form->addElement("static", null, "</br>");
//		$this->addTextAreaElement("14_exclusionary_specify", $this->indent . "If yes, specify:", array("14_exclusionary_conditions{@}=={@}yes"), "Required if specified 'yes'");
		$this->form->addElement("static", null, "</br>");

	}

	function _page3()
	{
		$this->form->addElement("static", null, "</br>");
		$this->form->addElement("header", null, "Neurological Examination");
		$this->form->addElement("static", null, "</br>");

		$normAbnorm = array(null=>"", "1_normal"=>"1 Normal", "2_abnormal"=>"2 Abnormal", "not_answered"=>"Not Answered");

		$cranial_nerves = array("II"=>"II", "perral"=>"Perral", "visual_fields"=>"Visual fields", "III_IV_VI"=>"III IV VI", "EOM"=>"EOMs", "nystagmus"=>"Nystagmus", "V"=>"V", "VII"=>"VII", "VIII"=>"VIII", "IX_X"=>"IX X", "XI"=>"XI", "XII"=>"XII");
		$this->form->addElement("static", null, "<b>1. Cranial nerves</b>");

		foreach ($cranial_nerves as $field=>$value)
		{			
			$this->form->addElement("select", "cranial_$field", $this->indent . "$value:", $normAbnorm); 
			$this->addTextAreaElement("cranial_{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("cranial_$field{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
		}
		
		$this->form->addElement("static", null, "<b>2. Motor</b>");

		$motor = array("motor_arms_proximal"=>"Arms - proximal:", "motor_arms_distal"=>"Arms - distal:", "motor_legs_proximal"=>"Legs - proximal:", "motor_legs_distal"=>"Legs - distal:", "motor_tone"=>"Tone:", "motor_bulk"=>"Bulk:");

		foreach ($motor as $field => $value)
		{
			$this->form->addElement("select", "$field", $this->indent . "$value", $normAbnorm);
			$this->addTextAreaElement("{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("$field{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
		}

		$sensory = array("pinprick"=>"Pinprick", "fine_touch"=>"Fine touch", "position"=>"Position", "vibration"=>"Vibration");
		$this->form->addElement("static", null, "<b>3. Sensory</b>");
		
		foreach ($sensory as $field=>$value)
		{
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

		foreach ($frontal_lobe as $field=>$value)
		{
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

                $db =& Database::singleton();
                $visitLabel = $db->pselectOne("SELECT Visit_label from session where ID =:id", array('id'=>$_REQUEST['sessionID']));
                $noAb = array(null=>"", "1_normal"=>"1 Normal", "2_abnormal"=>"2 Abnormal", "not_answered"=>"Not Answered");
                if ($visitLabel == 'POIEP00') {
                        $normAbnorm = array(null=>"", "0"=>"0 Absent", "1"=>"1+ Low amplitude", "2"=>"2+ Normal", "3"=>"3+ Brisk", "4"=>"4+ Clonus", "not_answered"=>"Not Answered");
                } else {
                        $normAbnorm = array(null=>"", "0"=>"0 Absent", "1"=>"1 Decrease", "2"=>"2 Normal", "3"=>"3 Increase", "4"=>"4 Hyperactive", "not_answered"=>"Not Answered");
		}
	
		$this->form->addElement("static", null, "<b>7.</b>");
		
		$bodyPart = array("biceps_right"=>"Biceps - right", "biceps_left"=>"Biceps - left", "triceps_right"=>"Triceps - right", "triiceps_left"=>"Triceps - left", "brachioradialis_right"=>"Brachioradialis - right", "brachioradialis_left"=>"Brachioradialis - left", "knee_right"=>"Knee - right", "knee_left"=>"Knee - left", "ankle_right"=>"Ankle - right", "ankle_left"=>"Ankle - left", "plantar_response_right"=>"Plantar response- right", "plantar_response_left"=>"Plantar response - left");

		foreach($bodyPart as $field=>$value)
		{
                        $this->form->addElement("select", "{$field}_normality", $this->indent . "$value:" . " (1/2)", $noAb);
			$this->form->addElement("select", "$field", $this->indent . "$value:" . " (0/1/2/3/4)", $normAbnorm);
			$this->addTextAreaElement("{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("{$field}_abnormalities{@}=={@}NEVER_REQUIRED"));
                        if ($visitLabel == 'POIEP00' && ("$field" == "plantar_response_left" || "$field" == "plantar_response_right")) {
                            $this->XINRegisterRule("$field", array("$field{@}=={@}NEVER_REQUIRED"));
                        }
                        if ($visitLabel == 'PREEL00') {
                            $this->XINRegisterRule("{$field}_normality", array("{$field}_normality{@}=={@}NEVER_REQUIRED"));
                        }
		}

        	$this->form->addElement("static", null, "</br>");
		$neurological = array("cranial_nerve"=>"Cranial nerve functions", "tendon_reflexes"=>"Deep tendon reflexes (including Babinski)", "motor_exam"=>"Motor examination, including muscle tone, tremor or cog-wheeling", "gait_station"=>"Gait and station (including Rombe procedure)", "primitive_reflexes"=>"Primitive reflexes (snout, visual or tactile suck, grasp, glabellar Palmomental)", "sensorium"=>"Sensorium", "range_affect"=>"Range or affect", "expressive_speech"=>"Expressive speech");
	
		$this->form->addElement("static", null, "14. Summary of neurological findings:");
        	$this->form->addElement("static", null, "</br>");

		foreach ($neurological as $field=>$value)
		{
			$this->form->addElement("select", "14_$field", $this->indent . "$value:", array(null=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered"));
			$this->addTextAreaElement("14_{$field}_abnormal", $this->indent . $this->indent . "If abnormal, specify:", array("14_$field{@}=={@}abnormal"), "Required if specified 'abnormal'");
                        $db =& Database::singleton();
                        $visitLabel = $db->pselectOne("SELECT Visit_label from session where ID =:id", array('id'=>$_REQUEST['sessionID']));
                        if ($visitLabel == 'POIEP00') {
                            $this->XINRegisterRule("14_$field", array("14_$field{@}=={@}NEVER_REQUIRED"));
                        }
		}
        	$this->form->addElement("static", null, "</br>");
	}
	
	function score()
	{

	$db =& Database::singleton();

//        $this->_nullScores($this->scoreLabels);

        $query = "SELECT * FROM $this->table WHERE CommentID = '$this->commentID'";
        $record = array();
        $record = $db->pselectRow($query, array());

        if (!($record["4_weight_units"] === "not_answered" || $record["5_height_units"] === "not_answered")) {
                $height_meters = $record["5_height"] / 100.0;
                $scores["bmi"] = $record["4_weight"] / ($height_meters * $height_meters);
        } else {
                $scores["bmi"] = null;
        }

        $scores["CAIDE_age_subscore"] = 5;
        $scores["CAIDE_education_subscore"] = null;
        $scores["CAIDE_sex_subscore"] = null;
        $scores["CAIDE_systolic_bp_subscore"] = null;
        $scores["CAIDE_BMI_subscore"] = null;
        $scores["CAIDE_cholesterol_subscore"] = null;
        $scores["CAIDE_activity_subscore"] = null;
        $scores["CAIDE_APOE_4_subscore"] = null;
        $scores["CAIDE"] = null;

        $sessionid = $db->pselectOne("SELECT sessionid from flag where CommentID=:cid", array("cid"=>$this->getCommentID()));
        $general_information_commentid = $db->pselectOne("SELECT commentid from flag where sessionid={$sessionid} and test_name='general_information'", array());
        $lab_commentid = $db->pselectOne("SELECT commentid from flag where sessionid={$sessionid} and test_name='lab'", array());

        $education = $db->pselectOne("SELECT 4_education from general_information where CommentID=:cid", array("cid"=>$general_information_commentid));
        if ($education >= 10) {
            $scores["CAIDE_education_subscore"] = '0';
        } elseif ($education >= 7) {
            $scores["CAIDE_education_subscore"] = '3';
        } elseif ($education >= 0) {
            $scores["CAIDE_education_subscore"] = '4';
        }

        $candid = $db->pselectOne("SELECT candid from session where id=:sid", array("sid"=>$sessionid));
        $gender = $db->pselectOne("SELECT Gender from candidate where candid=:cid", array("cid"=>$candid));
        switch ($gender) {
            case "Female":
                $scores["CAIDE_sex_subscore"] = '0';
                break;
            case "Male":
                $scores["CAIDE_sex_subscore"] = '1';
                break;
        }

        $bp = $db->pselectOne("SELECT 1_blood_pressure from general_physical where CommentID=:cid", array("cid"=>$this->getCommentID()));
        if (substr_count($bp, '/') == 1) {
            $systolic = current(explode("/", $bp));
            if ($systolic <= 140) {
                $scores["CAIDE_systolic_bp_subscore"] = '0';
            } elseif ($systolic > 140) {
                $scores["CAIDE_systolic_bp_subscore"] = '2';
            }
        }

        if ($scores["bmi"] <= 30 && $scores["bmi"] > 0) {
            $scores["CAIDE_BMI_subscore"] = '0';
        } elseif ($scores["bmi"] > 30) {
            $scores["CAIDE_BMI_subscore"] = '2';
        }

        $cholesterol = $db->pselectOne("SELECT lipid_cholesterol_result from lab where CommentID=:cid", array("cid"=>$lab_commentid));
        if (!is_null($cholesterol) && $cholesterol != '' && !is_array($cholesterol)) {
            $cholesterol = floatval($cholesterol);
            if ($cholesterol <= 6.5 && $cholesterol >= 0.0) {
                $scores["CAIDE_cholesterol_subscore"] = '0';
            } elseif ($cholesterol > 6.5) {
                $scores["CAIDE_cholesterol_subscore"] = '1';
            }
        }

        $activity = $db->pselectOne("SELECT 22_activity_level from general_information where CommentID=:cid", array("cid"=>$general_information_commentid));
        if (!empty($activity) && $activity != 'not_answered') {
            if ($activity == 'light_intensity' || $activity == 'reg_light_intensity') {
                $scores["CAIDE_activity_subscore"] = '1';
            } elseif ($activity == 'reg_mod_intensity' || $activity == 'reg_high_intensity') {
                $scores["CAIDE_activity_subscore"] = '0';
            }
        }

        $pscid = $db->pselectOne("SELECT PSCID from candidate where candid=:cid", array("cid"=>$candid));
        $apoe = $db->pselectOne("SELECT apoE_allele_no from genetics where PSCID='{$pscid}'", array());
        if (!is_null($apoe) && $apoe != '' && !is_array($apoe)) {
            if ($apoe == '0') {
                $scores["CAIDE_APOE_4_subscore"] = '0';
            } elseif ($apoe == '1' || $apoe == '2') {
                $scores["CAIDE_APOE_4_subscore"] = '2';
            }
        }

        if ($scores["CAIDE_age_subscore"] != null && $scores["CAIDE_education_subscore"] != null && $scores["CAIDE_sex_subscore"] != null && $scores["CAIDE_systolic_bp_subscore"] != null && $scores["CAIDE_BMI_subscore"] != null && $scores["CAIDE_cholesterol_subscore"] != null && $scores["CAIDE_activity_subscore"] != null && $scores["CAIDE_APOE_4_subscore"] != null) {
            $scores["CAIDE"] = $scores["CAIDE_age_subscore"] + $scores["CAIDE_education_subscore"] + $scores["CAIDE_sex_subscore"] + $scores["CAIDE_systolic_bp_subscore"] + $scores["CAIDE_BMI_subscore"] + $scores["CAIDE_cholesterol_subscore"] + $scores["CAIDE_activity_subscore"] + $scores["CAIDE_APOE_4_subscore"];
        }


//	print_r($scores);

        // save scores
        $result = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));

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

<?php

class NDB_BVL_Instrument_general_medical_history extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

	var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");

	/*
	INSERT INTO test_names VALUES ('', 'general_medical_history', 'Demographics', '0', '1');

	INSERT INTO instrument_subtests VALUES('', 'general_medical_history', 'general_medical_history_page1', 'Exclusionary Factors', 1);

	INSERT INTO test_battery VALUES ('', 'general_medical_history', '150', '210', 'Y', 'Screening', '1');
	INSERT INTO test_battery VALUES ('', 'general_medical_history', '300', '420', 'Y', 'Screening', '2');
	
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
		$this->testName = "general_medical_history";           // test_names.Test_name
		$this->table = 'general_medical_history';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array("9_past_conditions", "10_past_diagnoses", "12_other_diagnoses", "13_other_diagnoses", "14_other_diagnoses");

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_peptic_ulcer_complications');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate'); 
		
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
		if(preg_match("/general_medical_history(_page[0-9]+)/",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "General Medical History");
        	$this->form->addElement("static", null, "</br>");


		// automatically adds examiner & date of administration
		$this->_addMetadataFields();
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

	}

	function _page1(){

        	$this->form->addElement("header", null, "General Medical History");
        	$this->form->addElement("static", null, "</br>");
                $this->form->addElement("static", "medical_condition_summary", "Medical condition summary:");
                $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "1_peptic_ulcer_complications", "1. History of peptic ulcer disease complicated by perforation, hemorrhage or obstruction?", $this->yesNo);
        	$this->form->addElement("static", null, $this->indent . "<b>If yes, not eligible.</b>");
		$this->form->addElement("select", "2_peptic_ulcer_uncomplicated", "2. Uncomplicated peptic ulcer with symptoms within 28 days prior to eligibility visit?", $this->yesNo);
        	$this->form->addElement("static", null, $this->indent . "<b>If yes, not eligible.</b>");

		$treatments = array(null=>"", "a_never"=>"a Never treated", "b_treated"=>"b Treated in the past", "c_currently_treated"=>"c Currently treated", "not_answered"=>"Not Answered"); 
        	$this->form->addElement("select", "3_treatment_hypertension", "3. Treatment for hypertension:", $treatments);
        	$this->form->addElement("select", "4_treatment_hyperlipidemia", "4. Treatment for hyperlipidemia:", $treatments);
        	$this->form->addElement("select", "5_treatment_diabetes", "5. Treatment for diabetes:", $treatments);
		$this->form->addElement("static", null, "6. Strokes:");
		$this->form->addElement("select", "6_strokes", $this->indent . "a. Has participant ever had stroke?", $this->yesNo);
		$this->addNumericElement("6_strokes_number", $this->indent . "b. If yes, how many?");
        $this->XINRegisterRule("6_strokes_number", array("6_strokes{@}=={@}yes"), "Required if specified 'yes'", '6_strokes_number_group');
		$this->addTextElement("6_strokes_year", $this->indent . "c. If yes, year of last stroke:", array("6_strokes{@}=={@}yes"), "Required if specified 'yes'");
		$this->form->addElement("select", "7_tia",  "7. Has the participant ever had a transient ischemic attack (TIA)?", $this->yesNo);
		$this->form->addElement("select", "8_head_injury", "8. Has the participant ever had a head injury that caused loss of consciousness or amnesia lasting for an hour or longer?", $this->yesNo);
		$this->form->addElement("select", "9_past_conditions", "9. Has the participant ever had any of the following (select all that apply):", array(null=>"", "none"=>"None", "a_brain_surgery"=>"a Brain surgery", "b_penetrating_brain_surgery"=>"b Penetrating brain surgery", "c_depressed_skull_fracture"=>"c Depressed skull fracture", "d_coronary_artery_bypass"=>"d Coronary artery bypass surgery", "e_angioplasty"=>"e Angioplasty", "not_answered"=>"Not Answered"), array("multiple"));
		
		$this->form->addElement("select", "10_past_diagnoses", "10. Has the participant ever been diagnosed with (select all that apply):", array(null=>"", "none"=>"None", "a_cancer"=>"a Cancer (specify)", "b_depression"=>"b Clinical depression, chronic anxiety or psychiatric illness (specify)", "c_angina"=>"c Angina, which lasted half an hour or more", "d_congestive_heart_disease"=>"d Congestive heart disease or failure", "e_myocardial_infarction"=>"e Myocardial infarction (specify year of most recent)", "f_atrial_fibrillation"=>"f Atrial fibrillation/arrhythmia/palpitations", "g_asthma"=>"g Asthma", "h_emphysema"=>"h Emphysema or chronic obstructive pulmonary disease", "i_parkinsons"=>"i Parkinson's disease", "j_other_neurodegenerative"=>"j Other neurodegenerative disorder (specify)", "k_epilepsy"=>"k Epilepsy (specify year of most recent seizure)", "l_arthritis"=>"l Rheumatoid arthritis", "m_osteoarthritis"=>"m Osteoarthritis", "n_osteoporosis"=>"n Osteoporosis", "o_diverticulitis"=>"o Diverticulitis", "p_polyps"=>"p Polyps", "q_autoimmune_disorder"=>"q Autoimmune disorder (specify)", "r_migraine"=>"r Severe headaches, migraine", "s_thyroidism"=>"s Hypo/Hyperthyroidism", "t_macular_degeneration"=>"t Macular degeneration", "u_cataracts"=>"u Cataracts", "v_other"=>"v Other diagnosis (specify)", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("10_a_cancer_specify", $this->indent . "If you selected 'a) Cancer', specify:");
        $this->XINRegisterRule("10_a_cancer_specify", array("10_past_diagnoses{@}=={@}a_cancer"), "Required if you specified 'cancer'");
		$this->addTextAreaElement("10_b_depression_specify", $this->indent . "If you selected 'b) Clinical depression, chronic anxiety or psychiatric illness', specify:", array("10_past_diagnoses{@}=={@}b_depression"), "Required if you specified 'clinical depression'");
		$this->addTextAreaElement("10_e_myocardial_infraction_specify", $this->indent . "If you selected 'e) Myocardial infarction', specify year of most recent:", array("10_past_diagnoses{@}=={@}e_myocardial_infraction"), "Required if you specified 'myocardial infraction'");
		$this->addTextAreaElement("10_j_other_neurodegenerative_specify", $this->indent . "If you selected 'j) Other neurodegenerative disorder', specify:", array("10_past_diagnoses{@}=={@}j_other_neurodegenerative"), "Required if you specified 'other neurodegenerative disorder");
		$this->addTextAreaElement("10_k_epilepsy_specify", $this->indent . "If you selected 'k) Epilepsy', specify year of most recent seizure:", array("10_past_diagnoses{@}=={@}k_epilepsy"), "Required if you specified 'epilepsy'");
		$this->addTextAreaElement("10_q_autoimmune_disorder_specify", $this->indent . "If you selected 'q) Autoimmune disorder', specify:", array("10_past_diagnoses{@}=={@}q_autoimmune_disorder"), "Required if you specified 'autoimmune disorder'");
		$this->addTextAreaElement("10_v_other_specify", $this->indent . "If you selected 'v) Other diagnosis', specify:", array("10_past_diagnoses{@}=={@}v_other"), "Required if you specified 'other diagnosis'");

		$yesNoNA = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_applicable"=>"Not Applicable", "not_answered"=>"Not Answered");
		$this->form->addElement("select", "11_prostate_hypertrophy", "11. Has the participant ever had prostate hypertrophy?", $yesNoNA);
		$this->form->addElement("select", "12_other_diagnoses", "12. Has the participant ever been diagnosed with (select all that apply):", array(null=>"", "none"=>"None", "a_infectious_hepatitis"=>"a Infectious hepatitis", "b_cirrhosis"=>"b Cirrhosis", "c_obstructive_jaundice"=>"c Obstructive jaundice", "d_other_liver"=>"d Other liver disease (specify)", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("12_d_other_liver_specify", $this->indent . "If you selected 'd Other liver disease', specify:");
        $this->XINRegisterRule("12_d_other_liver_specify", array("12_d_other_liver_specify{@}=={@}NEVER_REQUIRED"), "This field is required.");
		$this->form->addElement("select", "13_other_diagnoses", "13. Has the participant ever been diagnosed with (select all that apply):", array(null=>"", "none"=>"None", "a_kidney_stones"=>"a Kidney or ureter stones", "b_renal_insufficiency"=>"b Renal insufficiency", "c_other_kidney"=>"c Other kidney disease (specify)", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("13_c_other_kidney_specify", $this->indent . "If you selected 'c Other kidney disease', specify:");
        $this->XINRegisterRule("13_c_other_kidney_specify", array("13_c_other_kidney_specify{@}=={@}NEVER_REQUIRED"));
		$this->form->addElement("select", "14_other_diagnoses", "14. Has the participant ever been diagnosed with (select all that apply):", array(null=>"", "none"=>"None", "a_ms"=>"a Multiple Sclerosis", "b_huntingtons"=>"b Huntington's disease", "c_hydrocephalus"=>"c Hydrocephalus", "d_encephalitis"=>"d Encephalitis", "e_toxi_exposure"=>"e Exposure to toxic chemicals (e.g. lead, asbestos)", "f_lupus"=>"f Lupus", "g_meningitis"=>"g Meningitis", "h_polio"=>"h Polio", "i_rheumatic_fever"=>"i Rheumatic fever", "j_scarlet_fever"=>"j Scarlet fever", "k_syphilis"=>"k Syphilis", "not_answered"=>"Not Answered"), array("multiple"));
		$this->form->addElement("select", "15_surgery", "15. Has the participant had surgery in the past?", $this->yesNo);
		$this->addTextAreaElement("15_surgery_1", $this->indent . "If yes, list each surgical procedure and year performed:", array("15_surgery{@}=={@}yes"), "Required if specified 'yes'");
//		$this->addTextElement("15_surgery_1_year", $this->indent . "If yes, specify surgery 1 year:", array("15_surgery{@}=={@}yes"), "Required if specified 'yes'" );
//		$this->addTextAreaElement("15_surgery_2", $this->indent . "If yes, specify surgery 2:", array("15_surgery_2{@}=={@}NEVER_REQUIRED"));
		
                //bad engrish
                $this->form->addElement("select", "planned_surgery", "16. Has the participant have surgery planned for the following years (elective surgeries?)", $this->yesNo);
                $this->addTextAreaElement("planned_surgery_specify", $this->indent . "If yes, list each surgical procedure planned and year planned:", array("planned_surgery{@}=={@}yes"), "Required if specified 'yes'");
                $db =& Database::singleton();
                $visitLabel = $db->pselectOne("SELECT Visit_label from session where ID =:id", array('id'=>$_REQUEST['sessionID']));
                if ($visitLabel != 'POIEP00') {
                    $this->XINRegisterRule("planned_surgery", array("planned_surgery{@}=={@}NEVER_REQUIRED"));
                }

		$this->form->addElement("select", "16_hospitalizations", "17. Has the participant had any hospitalizations in the past?", $this->yesNo);
		$this->addTextAreaElement("16_hospitalizations_number", $this->indent . "If yes, number of hospitalizations and total number of days (approx.):", array("16_hospitalizations{@}=={@}yes"), "Required if specified 'yes'");
//		$this->addTextAreaElement("16_hospitalizations_days", $this->indent . "If yes, specify total number of days (approx.):", array("16_hospitalizations{@}=={@}yes"), "Required if specified 'yes'");
        	$this->form->addElement("static", null, "</br>");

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


        function score()
        {

        //get the saved scores
        $db =& Database::singleton();

        $concat = "";
        $saved_data = "SELECT * FROM $this->table WHERE CommentID = '$this->commentID'";
        $results = $db->pselectRow($saved_data, array());
        if ($results['1_peptic_ulcer_complications'] == 'yes') {
            $concat = $concat . "History of peptic ulcer disease complicated by perforation, hemorrhage or obstruction;";
        }
        if ($results['2_peptic_ulcer_uncomplicated'] == 'yes') {
            $concat = $concat . "Uncomplicated peptic ulcer with symptoms within 28 days prior to eligibility visit;";
        }
        if ($results['3_treatment_hypertension'] != 'not_answered') {
            switch ($results['3_treatment_hypertension']) {
                case "a_never":
                    $concat = $concat . "hypertension (never treated);";
                    break;
                case "b_treated":
                    $concat = $concat . "hypertension (treated in the past);";
                    break;
                case "c_currently_treated":
                    $concat = $concat . "hypertension (currently treated);";
                    break;
            }
        }
        if ($results['4_treatment_hyperlipidemia'] != 'not_answered') {
            switch ($results['4_treatment_hyperlipidemia']) {
                case "a_never":
                    $concat = $concat . "hyperlipidemia (never treated);";
                    break;
                case "b_treated":
                    $concat = $concat . "hyperlipidemia (treated in the past);";
                    break;
                case "c_currently_treated":
                    $concat = $concat . "hyperlipidemia (currently treated);";
                    break;
            }
        }
        if ($results['5_treatment_diabetes'] != 'not_answered') {
            switch ($results['5_treatment_diabetes']) {
                case "a_never":
                    $concat = $concat . "diabetes (never treated);";
                    break;
                case "b_treated":
                    $concat = $concat . "diabetes (treated in the past);";
                    break;
                case "c_currently_treated":
                    $concat = $concat . "diabetes (currently treated);";
                    break;
            }
        }
        if ($results['6_strokes'] == 'yes') {
            if ($results['6_strokes_number_status'] == 'not_answered') {
                $concat = $concat . "strokes (number = " . "not answered" . ";";
            } else {
                $concat = $concat . "strokes (number = " . $results['6_strokes_number'] . ";";
            }
            if ($results['6_strokes_year_status'] == 'not_answered') {
                $concat = $concat . "last stroke = " . "not answered" . ");";
            } else {
                $concat = $concat . "last stroke = " . $results['6_strokes_year'] . ");";
            }
        }
        if ($results['7_tia'] == 'yes') {
            $concat = $concat . "transient ischemic attack (TIA);";
        }
        if ($results['8_head_injury'] == 'yes') {
            $concat = $concat . "head injury that caused loss of consciousness or amnesia lasting for an hour or longer;";
        }
        if ($results['9_past_conditions'] != 'none' && $results['9_past_conditions'] != NULL && $results['9_past_conditions'] != 'not_answered') {
            $a = explode("{@}", $results['9_past_conditions']);
            foreach ($a as $b) {
                if ($b == 'a_brain_surgery') {
                    $concat = $concat . "brain surgery;";
                }
                if ($b == 'b_penetrating_brain_surgery') {
                    $concat = $concat . "penetrating brain surgery;";
                }
                if ($b == 'c_depressed_skull_fracture') {
                    $concat = $concat . "depressed skull fracture;";
                }
                if ($b == 'd_coronary_artery_bypass') {
                    $concat = $concat . "coronary artery bypass surgery;";
                }
                if ($b == 'e_angioplasty') {
                    $concat = $concat . "angioplasty;";
                }
            }
        }
        if ($results['10_past_diagnoses'] != 'none' && $results['10_past_diagnoses'] != NULL && $results['10_past_diagnoses'] != 'not_answered') {
            $a = explode("{@}", $results['10_past_diagnoses']);
            foreach ($a as $b) {
                if ($b == 'a_cancer') {
                    if ($results["10_{$b}_specify_status"] == 'not_answered') {
                        $concat = $concat . "cancer;";
                    } else {
                        $concat = $concat . "cancer (" . $results["10_{$b}_specify"] . ");";
                    }
                }
                if ($b == 'b_depression') {
                    if ($results["10_{$b}_specify_status"] == 'not_answered') {
                        $concat = $concat . "clinical depression, chronic anxiety or psychiatric illness;";
                    } else {
                        $concat = $concat . "clinical depression, chronic anxiety or psychiatric illness (" . $results["10_{$b}_specify"] . ");";
                    }
                }
                if ($b == 'c_angina') {
                    $concat = $concat . "angina, which lasted half an hour or more;";
                }
                if ($b == 'd_congestive_heart_disease') {
                    $concat = $concat . "congestive heart disease or failure;";
                }
                if ($b == 'e_myocardial_infarction') {
                    if ($results["10_e_myocardial_infraction_specify_status"] == 'not_answered') {
                        $concat = $concat . "myocardial infraction;";
                    } else {
                        $concat = $concat . "myocardial infraction (specify year of most recent) (" . $results["10_e_myocardial_infraction_specify"] . ");";
                    }
                }
                if ($b == 'f_atrial_fibrillation') {
                    $concat = $concat . "atrial fibrillation/arrhythmia/palpitations;";
                }
                if ($b == 'g_asthma') {
                    $concat = $concat . "asthma;";
                }
                if ($b == 'h_emphysema') {
                    $concat = $concat . "emphysema or chronic obstructive pulmonary disease;";
                }
                if ($b == 'i_parkinsons') {
                    $concat = $concat . "parkinson's disease;";
                }
                if ($b == 'j_other_neurodegenerative') {
                    if ($results["10_{$b}_specify_status"] == 'not_answered') {
                        $concat = $concat . "other neurodegenerative disorder;";
                    } else {
                        $concat = $concat . "other neurodegenerative disorder (" . $results["10_{$b}_specify"] . ");";
                    }
                }
                if ($b == 'k_epilepsy') {
                    if ($results["10_{$b}_specify_status"] == 'not_answered') {
                        $concat = $concat . "epilepsy;";
                    } else {
                        $concat = $concat . "eilepsy (specify year of most recent seizure) (" . $results["10_{$b}_specify"] . ");";
                    }
                }
                if ($b == 'l_arthritis') {
                    $concat = $concat . "rheumatoid arthritis;";
                }
                if ($b == 'm_osteoarthritis') {
                    $concat = $concat . "osteoarthritis;";
                }
                if ($b == 'n_osteoporosis') {
                    $concat = $concat . "osteoporosis;";
                }
                if ($b == 'o_diverticulitis') {
                    $concat = $concat . "diverticulitis;";
                }
                if ($b == 'p_polyps') {
                    $concat = $concat . "polyps;";
                }
                if ($b == 'q_autoimmune_disorder') {
                    if ($results["10_{$b}_specify_status"] == 'not_answered') {
                        $concat = $concat . "autoimmune disorder;";
                    } else {
                        $concat = $concat . "autoimmune disorder (" . $results["10_{$b}_specify"] . ");";
                    }
                }
                if ($b == 'r_migraine') {
                    $concat = $concat . "severe headaches, migraine;";
                }
                if ($b == 's_thyroidism') {
                    $concat = $concat . "hypo/hyperthyroidism;";
                }
                if ($b == 't_macular_degeneration') {
                    $concat = $concat . "macular degeneration;";
                }
                if ($b == 'u_cataracts') {
                    $concat = $concat . "cataracts;";
                }
                if ($b == 'v_other') {
                    if ($results["10_{$b}_specify_status"] == 'not_answered') {
                        $concat = $concat . "other diagnosis;";
                    } else {
                        $concat = $concat . "other diagnosis (" . $results["10_{$b}_specify"] . ");";
                    }
                }
            }
        }
        if ($results['11_prostate_hypertrophy'] == 'yes') {
            $concat = $concat . "prostate hypertrophy;";
        }
        if ($results['12_other_diagnoses'] != 'none' && $results['12_other_diagnoses'] != NULL && $results['12_other_diagnoses'] != 'not_answered') {
            $a = explode("{@}", $results['12_other_diagnoses']);
            foreach ($a as $b) {
                if ($b == 'a_infectious_hepatitis') {
                    $concat = $concat . "infectious hepatitis;";
                }
                if ($b == 'b_cirrhosis') {
                    $concat = $concat . "cirrhosis;";
                }
                if ($b == 'c_obstructive_jaundice') {
                    $concat = $concat . "obstructive jaundice;";
                }
                if ($b == 'd_other_liver') {
                    if ($results["12_{$b}_specify_status"] == 'not_answered') {
                        $concat = $concat . "other liver disease;";
                    } else {
                        $concat = $concat . "other liver disease (" . $results["12_{$b}_specify"] . ");";
                    }
                }
            }
        }
        if ($results['13_other_diagnoses'] != 'none' && $results['13_other_diagnoses'] != NULL && $results['13_other_diagnoses'] != 'not_answered') {
            $a = explode("{@}", $results['13_other_diagnoses']);
            foreach ($a as $b) {
                if ($b == 'a_kidney_stones') {
                    $concat = $concat . "kidney or ureter stones;";
                }
                if ($b == 'b_renal_insufficiency') {
                    $concat = $concat . "renal insufficiency;";
                }
                if ($b == 'c_other_kidney') {
                    if ($results["13_{$b}_specify_status"] == 'not_answered') {
                        $concat = $concat . "other kidney disease;";
                    } else {
                        $concat = $concat . "other kidney disease (" . $results["13_{$b}_specify"] . ");";
                    }
                }
            }
        }
        if ($results['14_other_diagnoses'] != 'none' && $results['14_other_diagnoses'] != NULL && $results['14_other_diagnoses'] != 'not_answered') {
            $a = explode("{@}", $results['14_other_diagnoses']);
            foreach ($a as $b) {
                if ($b == 'a_ms') {
                    $concat = $concat . "multiple sclerosis;";
                }
                if ($b == 'b_huntingtons') {
                    $concat = $concat . "huntington's disease;";
                }
                if ($b == 'c_hydrocephalus') {
                    $concat = $concat . "hydrocephalus;";
                }
                if ($b == 'd_encephalitis') {
                    $concat = $concat . "encephalitis;";
                }
                if ($b == 'e_toxi_exposure') {
                    $concat = $concat . "exposure to toxic chemicals (e.g. lead, asbestos);";
                }
                if ($b == 'f_lupus') {
                    $concat = $concat . "lupus;";
                }
                if ($b == 'g_meningitis') {
                    $concat = $concat . "meningitis;";
                }
                if ($b == 'h_polio') {
                    $concat = $concat . "polio;";
                }
                if ($b == 'i_rheumatic_fever') {
                    $concat = $concat . "rheumatic fever;";
                }
                if ($b == 'j_scarlet_fever') {
                    $concat = $concat . "scarlet fever;";
                }
                if ($b == 'k_syphilis') {
                    $concat = $concat . "syphilis;";
                }
            }
        }
        if ($results['15_surgery'] == 'yes') {
            if ($results['15_surgery_1_status'] == 'not_answered') {
                $concat = $concat . "surgery in the past (procedures & years = " . "not answered" . ");";
            } else {
                $concat = $concat . "surgery in the past (procedures & years = " . $results['15_surgery_1'] . ");";
            }
        }
        if ($results['planned_surgery'] == 'yes') {
            if ($results['planned_surgery_specify_status'] == 'not_answered') {
                $concat = $concat . "planned surgery (procedures & years = " . "not answered" . ");";
            } else {
                $concat = $concat . "planned surgery (procedures & years = " . $results['planned_surgery_specify'] . ");";
            }
        }
        if ($results['16_hospitalizations'] == 'yes') {
            if ($results['16_hospitalizations_number_status'] == 'not_answered') {
                $concat = $concat . "hospitalizations in the past (number of times & days = " . "not answered" . ");";
            } else {
                $concat = $concat . "hospitalizations in the past (number of times & days = " . $results['16_hospitalizations_number'] . ");";
            }
        }

        // save scores
        $scores = array('medical_condition_summary' => $concat);
        $resultScores = $db->unsafeupdate($this->table, $scores, array("CommentID"=>$this->getCommentID()));

        }

}
?>


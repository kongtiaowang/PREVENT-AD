<?php

class NDB_BVL_Instrument_current_med_use extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

	var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
/*
	var $education_choices = array(null => "", "not_answered" => "Not Answered", "j_high" => "Junior High", "some_hs" => "Some Highschool", "some_college_12yr_degree" => "Some College 12yr Degree", "college_degree" => "College Degree", "some_grad_level" => "Some Graduate Level", "grad_degree" => "Graduate Degree");
*/
	/*
	INSERT INTO test_names VALUES ('', 'current_med_use', 'Demographics', '0', '1');

	INSERT INTO instrument_subtests VALUES('', 'current_med_use', 'current_med_use_page1', 'Exclusionary Factors', 1);
	INSERT INTO instrument_subtests VALUES('', 'current_med_use', 'current_med_use_page2', 'Medical History or MRI/Sedation', 2);

	INSERT INTO test_battery VALUES ('', 'current_med_use', '150', '210', 'Y', 'Screening', '1');
	INSERT INTO test_battery VALUES ('', 'current_med_use', '300', '420', 'Y', 'Screening', '2');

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
		$this->testName = "current_med_use";           // test_names.Test_name
		$this->table = 'current_med_use';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array("1_pain_relievers_su", "1_pain_relievers_prn", "2_histamine_su", "2_histamine_prn", "3_anticoagulant_su", "3_anticoagulant_prn", "4_corticosteroids_su", "4_corticosteroids_prn", "5_reductase_inhibitors_su", "5_reductase_inhibitors_prn", "6_cardiovascular_su", "6_cardiovascular_prn", "7_hormone_replacement_su", "7_hormone_replacement_prn", "8_vitamins_su", "8_vitamins_prn", "9_supplements_su", "9_supplements_prn", "10_osteoporosis_su", "10_osteoporosis_prn", "11_thyroid_su", "11_thyroid_prn", "12_allergy_su", "12_allergy_prn", "13_diabetes_su", "13_diabetes_prn", "14_corticosteroids_inhalator_su", "14_corticosteroids_inhalator_prn", "15_anxiolytics_benzodiazepines_su", "15_anxiolytics_benzodiazepines_prn", "16_antidepressants_su", "16_antidepressants_prn", "17_alpha_a1_su", "17_alpha_a1_prn", "1_pain_relievers_discontinued", "2_histamine_discontinued", "3_anticoagulant_discontinued", "4_corticosteroids_discontinued", "5_reductase_inhibitors_discontinued", "6_cardiovascular_discontinued", "7_hormone_replacement_discontinued", "8_vitamins_discontinued", "9_supplements_discontinued", "10_osteoporosis_discontinued", "11_thyroid_discontinued", "12_allergy_discontinued", "13_diabetes_discontinued", "14_corticosteroids_inhalator_discontinued", "15_anxiolytics_benzodiazepines_discontinued", "16_antidepressants_discontinued", "17_alpha_a1_discontinued", "18_discontinued_other", "1_pain_relievers_su_at_this_timepoint", "1_pain_relievers_prn_at_this_timepoint", "2_histamine_su_at_this_timepoint", "2_histamine_prn_at_this_timepoint", "3_anticoagulant_su_at_this_timepoint", "3_anticoagulant_prn_at_this_timepoint", "4_corticosteroids_su_at_this_timepoint", "4_corticosteroids_prn_at_this_timepoint", "5_reductase_inhibitors_su_at_this_timepoint", "5_reductase_inhibitors_prn_at_this_timepoint", "6_cardiovascular_su_at_this_timepoint", "6_cardiovascular_prn_at_this_timepoint", "7_hormone_replacement_su_at_this_timepoint", "7_hormone_replacement_prn_at_this_timepoint", "8_vitamins_su_at_this_timepoint", "8_vitamins_prn_at_this_timepoint", "9_supplements_su_at_this_timepoint", "9_supplements_prn_at_this_timepoint", "10_osteoporosis_su_at_this_timepoint", "10_osteoporosis_prn_at_this_timepoint", "11_thyroid_su_at_this_timepoint", "11_thyroid_prn_at_this_timepoint", "12_allergy_su_at_this_timepoint", "12_allergy_prn_at_this_timepoint", "13_diabetes_su_at_this_timepoint", "13_diabetes_prn_at_this_timepoint", "14_corticosteroids_inhalator_su_at_this_timepoint", "14_corticosteroids_inhalator_prn_at_this_timepoint", "15_anxiolytics_benzodiazepines_su_at_this_timepoint", "15_anxiolytics_benzodiazepines_prn_at_this_timepoint", "16_antidepressants_su_at_this_timepoint", "16_antidepressants_prn_at_this_timepoint", "17_alpha_a1_su_at_this_timepoint", "17_alpha_a1_prn_at_this_timepoint", "18_su_other_at_this_timepoint", "18_prn_other_at_this_timepoint");

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_pain_relievers_su');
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
		if(preg_match("/current_med_use(_page[0-9]+)/",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Current Medication Use");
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

        $this->form->addElement("header", null, "Current Medication Use");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("static", "current_summary", "Current Summary:");
        $this->form->addElement("static", null, "</br>");

        //q. 1
        $this->form->addElement("static", null, "1. Is the participant currently taking any non-steroidal anti-inflammatory, pain relieving, or aspirin-containing medications (select all that apply):");
		$this->form->addElement("select", "1_pain_relievers_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "acetaminophen"=>"Acetaminophen (Tylenol)", "acetylsalicylic_acid"=>"Acetylsalicylic Acid (Entrophen, Aspirin)", "celecoxib"=>"Celecoxib (Celebrex)", "ibuprofen"=>"Ibuprofen (Advil, Motrin)", "indomethacin"=>"Indomethacin (Indocid)", "naproxen"=>"Naproxen (Naprosyn, Aleve)", "diclofenac"=>"Diclofenac (Voltaren)", "meloxicam"=>"Meloxicam (Mobicox)", "diclofenac_sodique"=>"Diclofenac sodique - misoprostol (Arthrotec)", "piroxicam"=>"Piroxicam (Feldene)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("1_pain_relievers_su_other", $this->indent . $this->indent . "Other SU (specify):", array("1_pain_relievers_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "1_pain_relievers_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "acetaminophen"=>"Acetaminophen (Tylenol)", "acetylsalicylic_acid"=>"Acetylsalicylic Acid (Entrophen, Aspirin)", "celecoxib"=>"Celecoxib (Celebrex)", "ibuprofen"=>"Ibuprofen (Advil, Motrin)", "indomethacin"=>"Indomethacin (Indocid)", "naproxen"=>"Naproxen (Naprosyn, Aleve)", "diclofenac"=>"Diclofenac (Voltaren)", "meloxicam"=>"Meloxicam (Mobicox)", "diclofenac_sodique"=>"Diclofenac sodique - misoprostol (Arthrotec)", "piroxicam"=>"Piroxicam (Feldene)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("1_pain_relievers_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("1_pain_relievers_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "1_pain_relievers_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "acetaminophen"=>"Acetaminophen (Tylenol)", "acetylsalicylic_acid"=>"Acetylsalicylic Acid (Entrophen, Aspirin)", "celecoxib"=>"Celecoxib (Celebrex)", "ibuprofen"=>"Ibuprofen (Advil, Motrin)", "indomethacin"=>"Indomethacin (Indocid)", "naproxen"=>"Naproxen (Naprosyn, Aleve)", "diclofenac"=>"Diclofenac (Voltaren)", "meloxicam"=>"Meloxicam (Mobicox)", "diclofenac_sodique"=>"Diclofenac sodique - misoprostol (Arthrotec)", "piroxicam"=>"Piroxicam (Feldene)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("1_pain_relievers_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("1_pain_relievers_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("static", "1_pain_relievers_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "1_pain_relievers_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 2
        $this->form->addElement("static", null, "2. Is the participant currently taking any histamine H2 receptor antagonist/other gastrointestinal medications (select all that apply):");
		$this->form->addElement("select", "2_histamine_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above","cimetidine"=>"Cimetidine (Tagamet)", "famotidine"=>"Famotidine (Pepcid)", "lansoprazole"=>"Lansoprazole (Prevacid)", "omeprazole"=>"Omeprazole (Losec)", "ranitidine"=>"Ranitidine (Zantac)", "nexium"=>"Nexium", "patoprazole"=>"Pantoprazole (Pantoloc)", "tums"=>"Tums", "mylanta"=>"Mylanta", "maalox"=>"Maalox", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("2_histamine_su_other", $this->indent . $this->indent . "Other SU (specify):", array("2_histamine_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "2_histamine_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above","cimetidine"=>"Cimetidine (Tagamet)", "famotidine"=>"Famotidine (Pepcid)", "lansoprazole"=>"Lansoprazole (Prevacid)", "omeprazole"=>"Omeprazole (Losec)", "ranitidine"=>"Ranitidine (Zantac)", "nexium"=>"Nexium", "patoprazole"=>"Pantoprazole (Pantoloc)", "tums"=>"Tums", "mylanta"=>"Mylanta", "maalox"=>"Maalox", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("2_histamine_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("2_histamine_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "2_histamine_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above","cimetidine"=>"Cimetidine (Tagamet)", "famotidine"=>"Famotidine (Pepcid)", "lansoprazole"=>"Lansoprazole (Prevacid)", "omeprazole"=>"Omeprazole (Losec)", "ranitidine"=>"Ranitidine (Zantac)", "nexium"=>"Nexium", "patoprazole"=>"Pantoprazole (Pantoloc)", "tums"=>"Tums", "mylanta"=>"Mylanta", "maalox"=>"Maalox", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("2_histamine_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("2_histamine_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("static", "2_histamine_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
		$this->form->addElement("static", "2_histamine_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 3
        $this->form->addElement("static", null, "3. Is the participant currently taking any anticoagulant/antiplatelet medications (select all that apply):");
		$this->form->addElement("select", "3_anticoagulant_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "clopidogrel"=>"Clopidogrel (Plavix)", "heparin"=>"Heparin", "warfarin"=>"Warfarin (Coumadin)", "dipyridamole"=>"Dipyridamole (Aggrenox)", "ticlopidine"=>"Ticlopidine (Ticlid)", "dabigatran"=>"Dabigatran etexilate (Pradax)", " acenocoumaral"=>"Acenocoumaral (Sintrom)", "enoxaparin"=>"Enoxaparin (Lovenox)", "dalteparin"=>"Dalteparin (Fragmin)", "rivaroxaban"=>"Rivaroxaban (Xarelto)",  "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("3_anticoagulant_su_other", $this->indent . $this->indent . "Other SU (specify):", array("3_anticoagulant_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "3_anticoagulant_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "clopidogrel"=>"Clopidogrel (Plavix)", "heparin"=>"Heparin", "warfarin"=>"Warfarin (Coumadin)", "dipyridamole"=>"Dipyridamole (Aggrenox)", "ticlopidine"=>"Ticlopidine (Ticlid)", "dabigatran"=>"Dabigatran etexilate (Pradax)", " acenocoumaral"=>"Acenocoumaral (Sintrom)", "enoxaparin"=>"Enoxaparin (Lovenox)", "dalteparin"=>"Dalteparin (Fragmin)", "rivaroxaban"=>"Rivaroxaban (Xarelto)",  "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("3_anticoagulant_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("3_anticoagulant_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "3_anticoagulant_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "clopidogrel"=>"Clopidogrel (Plavix)", "heparin"=>"Heparin", "warfarin"=>"Warfarin (Coumadin)", "dipyridamole"=>"Dipyridamole (Aggrenox)", "ticlopidine"=>"Ticlopidine (Ticlid)", "dabigatran"=>"Dabigatran etexilate (Pradax)", " acenocoumaral"=>"Acenocoumaral (Sintrom)", "enoxaparin"=>"Enoxaparin (Lovenox)", "dalteparin"=>"Dalteparin (Fragmin)", "rivaroxaban"=>"Rivaroxaban (Xarelto)",  "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("3_anticoagulant_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("3_anticoagulant_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("static", "3_anticoagulant_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
		$this->form->addElement("static", "3_anticoagulant_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 4
        $this->form->addElement("static", null, "4. Is the participant currently taking any systemic corticosteroids (select all that apply):");
		$this->form->addElement("select", "4_corticosteroids_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "betamethasone"=>"Betamethasone sodium (Celestone)", "cortisol"=>"Cortisol", "cortisone"=>"Cortisone", "dexamethasone"=>"Dexamethasone (Decadron)", "hydrocortisone"=>"Hydrocortisone (Hydrocortone)", "methylprednisolone"=>"Methylprednisolone (Solu-medrol)", "prednisone"=>"Prednisone", "prednisolone"=>"Prednisolone (Prelone)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("4_corticosteroids_su_other", $this->indent . $this->indent . "Other SU (specify):", array("4_corticosteroids_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "4_corticosteroids_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "betamethasone"=>"Betamethasone sodium (Celestone)", "cortisol"=>"Cortisol", "cortisone"=>"Cortisone", "dexamethasone"=>"Dexamethasone (Decadron)", "hydrocortisone"=>"Hydrocortisone (Hydrocortone)", "methylprednisolone"=>"Methylprednisolone (Solu-medrol)", "prednisone"=>"Prednisone", "prednisolone"=>"Prednisolone (Prelone)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("4_corticosteroids_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("4_corticosteroids_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "4_corticosteroids_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "betamethasone"=>"Betamethasone sodium (Celestone)", "cortisol"=>"Cortisol", "cortisone"=>"Cortisone", "dexamethasone"=>"Dexamethasone (Decadron)", "hydrocortisone"=>"Hydrocortisone (Hydrocortone)", "methylprednisolone"=>"Methylprednisolone (Solu-medrol)", "prednisone"=>"Prednisone", "prednisolone"=>"Prednisolone (Prelone)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("4_corticosteroids_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("4_corticosteroids_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "4_corticosteroids_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "4_corticosteroids_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 5
        $this->form->addElement("static", null, "5. Is the participant currently taking any HMG-CO A reductase inhibitors (Statins) (select all that apply):");
		$this->form->addElement("select", "5_reductase_inhibitors_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "atorvastatin_calcium"=>"Atorvastatin calcium (Lipitor)", "simvastatin"=>"Simvastatin (Zocor)", "pravastatin_sodium"=>"Pravastatin sodium (Pravachol)", "lovastatin"=>"Lovastatin (Mevacor)", "fluvastatin_sodium"=>"Fluvastatin sodium (Lescol)", /*"lovastatin2"=>"Lovastatin (Advicor)",*/ "fenofibrate"=>"Fenofibrate (Tricor)", "cholestyramine"=>"Cholestyramine (Questran)", "gemfibrozil"=>"Gemfibrozil (Lopid)", "rosuvastatin"=>"Rosuvastatin (Crestor)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("5_reductase_inhibitors_su_other", $this->indent . $this->indent . "Other SU (specify):", array("5_reductase_inhibitors_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "5_reductase_inhibitors_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "atorvastatin_calcium"=>"Atorvastatin calcium (Lipitor)", "simvastatin"=>"Simvastatin (Zocor)", "pravastatin_sodium"=>"Pravastatin sodium (Pravachol)", "lovastatin"=>"Lovastatin (Mevacor)", "fluvastatin_sodium"=>"Fluvastatin sodium (Lescol)", /*"lovastatin2"=>"Lovastatin (Advicor)",*/ "fenofibrate"=>"Fenofibrate (Tricor)", "cholestyramine"=>"Cholestyramine (Questran)", "gemfibrozil"=>"Gemfibrozil (Lopid)", "rosuvastatin"=>"Rosuvastatin (Crestor)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("5_reductase_inhibitors_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("5_reductase_inhibitors_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "5_reductase_inhibitors_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "atorvastatin_calcium"=>"Atorvastatin calcium (Lipitor)", "simvastatin"=>"Simvastatin (Zocor)", "pravastatin_sodium"=>"Pravastatin sodium (Pravachol)", "lovastatin"=>"Lovastatin (Mevacor)", "fluvastatin_sodium"=>"Fluvastatin sodium (Lescol)", /*"lovastatin2"=>"Lovastatin (Advicor)",*/ "fenofibrate"=>"Fenofibrate (Tricor)", "cholestyramine"=>"Cholestyramine (Questran)", "gemfibrozil"=>"Gemfibrozil (Lopid)", "rosuvastatin"=>"Rosuvastatin (Crestor)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("5_reductase_inhibitors_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("5_reductase_inhibitors_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "5_reductase_inhibitors_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "5_reductase_inhibitors_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 6
        $this->form->addElement("static", null, "6. Is the participant currently taking any cardiovascular/antihypertensive medications (select all that apply):");
		$this->form->addElement("select", "6_cardiovascular_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "amlodipine_besylate"=>"Amlodipine besylate (Norvasc)", "atenol"=>"Atenolol (Tenormin)", "captopril"=>"Captopril (Capoten)", "clonidine"=>"Clonidine (Catapress)", "digoxin"=>"Digoxin (Lanoxin)", "diltiazem"=>"Diltiazem (Cardizem)", "doxazosin"=>"Doxazosin (Cardura)", "enalapril"=>"Enalapril (Vasotec)", "felodipine"=>"Felodipine (Plendil)", "furosemide"=>"Furosemide (Lasix)", "hydrochlorothiazide"=>"Hydrochlorothiazide (Hydrodiuril)", "hydrochlorothiazide_triamterene"=>"Hydrochlorothiazide+triamterene (Diazyde)", "lisinopril"=>"Lisinopril (Prinivil, Zestril)", "lozartan_potassium"=>"Lozartan potassium (Cozaar)", "lozartan_potassium_hydrochlorothiazide"=>"Lozartan potassium with hydrochlorothiazide (Hyzaar)", "metoprolol"=>"Metoprolol (Lopressor)", "nifedipine"=>"Nifedipine (Procardia, Adalat)", "propanolol"=>"Propanolol (Inderal)", "quinapril"=>"Quinapril (Accupril)", "terazosin"=>"Terazosin (Hytrin)", "valsartan"=>"Valsartan (Diovan)", "candesartan"=>"Candesartan (Atacand)", "verapamil"=>"Verapamil (Isoptin)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("6_cardiovascular_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("6_cardiovascular_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "6_cardiovascular_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "amlodipine_besylate"=>"Amlodipine besylate (Norvasc)", "atenol"=>"Atenolol (Tenormin)", "captopril"=>"Captopril (Capoten)", "clonidine"=>"Clonidine (Catapress)", "digoxin"=>"Digoxin (Lanoxin)", "diltiazem"=>"Diltiazem (Cardizem)", "doxazosin"=>"Doxazosin (Cardura)", "enalapril"=>"Enalapril (Vasotec)", "felodipine"=>"Felodipine (Plendil)", "furosemide"=>"Furosemide (Lasix)", "hydrochlorothiazide"=>"Hydrochlorothiazide (Hydrodiuril)", "hydrochlorothiazide_triamterene"=>"Hydrochlorothiazide+triamterene (Diazyde)", "lisinopril"=>"Lisinopril (Prinivil, Zestril)", "lozartan_potassium"=>"Lozartan potassium (Cozaar)", "lozartan_potassium_hydrochlorothiazide"=>"Lozartan potassium with hydrochlorothiazide (Hyzaar)", "metoprolol"=>"Metoprolol (Lopressor)", "nifedipine"=>"Nifedipine (Procardia, Adalat)", "propanolol"=>"Propanolol (Inderal)", "quinapril"=>"Quinapril (Accupril)", "terazosin"=>"Terazosin (Hytrin)", "valsartan"=>"Valsartan (Diovan)", "candesartan"=>"Candesartan (Atacand)", "verapamil"=>"Verapamil (Isoptin)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("6_cardiovascular_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("6_cardiovascular_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "6_cardiovascular_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "amlodipine_besylate"=>"Amlodipine besylate (Norvasc)", "atenol"=>"Atenolol (Tenormin)", "captopril"=>"Captopril (Capoten)", "clonidine"=>"Clonidine (Catapress)", "digoxin"=>"Digoxin (Lanoxin)", "diltiazem"=>"Diltiazem (Cardizem)", "doxazosin"=>"Doxazosin (Cardura)", "enalapril"=>"Enalapril (Vasotec)", "felodipine"=>"Felodipine (Plendil)", "furosemide"=>"Furosemide (Lasix)", "hydrochlorothiazide"=>"Hydrochlorothiazide (Hydrodiuril)", "hydrochlorothiazide_triamterene"=>"Hydrochlorothiazide+triamterene (Diazyde)", "lisinopril"=>"Lisinopril (Prinivil, Zestril)", "lozartan_potassium"=>"Lozartan potassium (Cozaar)", "lozartan_potassium_hydrochlorothiazide"=>"Lozartan potassium with hydrochlorothiazide (Hyzaar)", "metoprolol"=>"Metoprolol (Lopressor)", "nifedipine"=>"Nifedipine (Procardia, Adalat)", "propanolol"=>"Propanolol (Inderal)", "quinapril"=>"Quinapril (Accupril)", "terazosin"=>"Terazosin (Hytrin)", "valsartan"=>"Valsartan (Diovan)", "candesartan"=>"Candesartan (Atacand)", "verapamil"=>"Verapamil (Isoptin)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("6_cardiovascular_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("6_cardiovascular_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "6_cardiovascular_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "6_cardiovascular_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 7
        $this->form->addElement("static", null, "7. Is the participant currently taking any oestrogen or hormone replacement therapy or selective oestrogens receptor modulators (select all that apply):");
		$this->form->addElement("select", "7_hormone_replacement_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "conjugated_oestrogens"=>"Conjugated oestrogens (Premarin)", "raloxifene"=>"Raloxifene (Evista)", "tamoxifen"=>"Tamoxifen (Tamofen, Nolvadex)", "medroxyprogesteron_acetate"=>"Medroxyprogesteron acetate (Provera)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("7_hormone_replacement_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("7_hormone_replacement_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "7_hormone_replacement_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "conjugated_oestrogens"=>"Conjugated oestrogens (Premarin)", "raloxifene"=>"Raloxifene (Evista)", "tamoxifen"=>"Tamoxifen (Tamofen, Nolvadex)", "medroxyprogesteron_acetate"=>"Medroxyprogesteron acetate (Provera)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("7_hormone_replacement_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("7_hormone_replacement_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "7_hormone_replacement_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "conjugated_oestrogens"=>"Conjugated oestrogens (Premarin)", "raloxifene"=>"Raloxifene (Evista)", "tamoxifen"=>"Tamoxifen (Tamofen, Nolvadex)", "medroxyprogesteron_acetate"=>"Medroxyprogesteron acetate (Provera)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("7_hormone_replacement_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("7_hormone_replacement_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "7_hormone_replacement_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "7_hormone_replacement_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 8
        $this->form->addElement("static", null, "8. Is the participant currently taking any vitamins (select all that apply):");
		$this->form->addElement("select", "8_vitamins_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "multivitamins"=>"Multivitamins", "vit_b"=>"Vitamin B (any)", "vit_c"=>"Vitamin C", "vit_d"=>"Vitamin D", "vit_e"=>"Vitamin E", "vit_k"=>"Vitamin K", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
                $this->addTextAreaElement("8_vitamins_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("8_vitamins_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "8_vitamins_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "multivitamins"=>"Multivitamins", "vit_b"=>"Vitamin B (any)", "vit_c"=>"Vitamin C", "vit_d"=>"Vitamin D", "vit_e"=>"Vitamin E", "vit_k"=>"Vitamin K", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
                $this->addTextAreaElement("8_vitamins_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("8_vitamins_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "8_vitamins_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "multivitamins"=>"Multivitamins", "vit_b"=>"Vitamin B (any)", "vit_c"=>"Vitamin C", "vit_d"=>"Vitamin D", "vit_e"=>"Vitamin E", "vit_k"=>"Vitamin K", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));$this->addTextAreaElement("8_vitamins_other", $this->indent . "Other vitamins (specify):", array("8_vitamins{@}=={@}other"), "This field is required if you specified 'other'");
		$this->addTextAreaElement("8_vitamins_discontinued_other", $this->indent . $this->indent . "Other discontinued vitamins (specify):", array("8_vitamins_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "8_vitamins_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "8_vitamins_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 9
        $this->form->addElement("static", null, "9. Is the participant currently taking any supplements (select all that apply):");
		$this->form->addElement("select", "9_supplements_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "beta_carotene"=>"Beta-carotene", "calcium"=>"Calcium (any form)", "chondroitin"=>"Chondroitin", "cod_liver_oil"=>"Cod liver oil", "echinacea"=>"Echinacea", "fish_oil"=>"Fish oil", "flax_seed_oil"=>"Flax seed oil", "garlic"=>"Garlic", "gingko_biloba"=>"Gingko biloba", "glucosamine"=>"Glucosamine (any form)", "iron"=>"Iron", "magnesium"=>"Magnesium", "potassium"=>"Potassium (any form)", "selenium"=>"Selenium", "zinc"=>"Zinc", "coenzyme_q10"=>"Coenzyme Q10", "folic_acid"=>"Folic acid",  "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("9_supplements_su_other", $this->indent . $this->indent . "Other SU supplement (specify):", array("9_supplements_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "9_supplements_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "beta_carotene"=>"Beta-carotene", "calcium"=>"Calcium (any form)", "chondroitin"=>"Chondroitin", "cod_liver_oil"=>"Cod liver oil", "echinacea"=>"Echinacea", "fish_oil"=>"Fish oil", "flax_seed_oil"=>"Flax seed oil", "garlic"=>"Garlic", "gingko_biloba"=>"Gingko biloba", "glucosamine"=>"Glucosamine (any form)", "iron"=>"Iron", "magnesium"=>"Magnesium", "potassium"=>"Potassium (any form)", "selenium"=>"Selenium", "zinc"=>"Zinc", "coenzyme_q10"=>"Coenzyme Q10", "folic_acid"=>"Folic acid",  "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("9_supplements_prn_other", $this->indent . $this->indent . "Other PRN supplement (specify):", array("9_supplements_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "9_supplements_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "beta_carotene"=>"Beta-carotene", "calcium"=>"Calcium (any form)", "chondroitin"=>"Chondroitin", "cod_liver_oil"=>"Cod liver oil", "echinacea"=>"Echinacea", "fish_oil"=>"Fish oil", "flax_seed_oil"=>"Flax seed oil", "garlic"=>"Garlic", "gingko_biloba"=>"Gingko biloba", "glucosamine"=>"Glucosamine (any form)", "iron"=>"Iron", "magnesium"=>"Magnesium", "potassium"=>"Potassium (any form)", "selenium"=>"Selenium", "zinc"=>"Zinc", "coenzyme_q10"=>"Coenzyme Q10", "folic_acid"=>"Folic acid",  "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("9_supplements_discontinued_other", $this->indent . $this->indent . "Other discontinued supplement (specify):", array("9_supplements_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "9_supplements_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "9_supplements_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 10
        $this->form->addElement("static", null, "10. Is the participant currently taking any osteoporosis medications (select all that apply):");
		$this->form->addElement("select", "10_osteoporosis_su", $this->indent . "Sustained Use (SU):",  array(null=>"", "none"=>"None of the above", "alendronate"=>"Alendronate (Fosamax)", "risedronate"=>"Risedronate (Actonel)", "raloxifene"=>"Raloxifene (Evista)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("10_osteoporosis_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("10_osteoporosis_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "10_osteoporosis_prn", $this->indent . "Per-need Use (PRN):",  array(null=>"", "none"=>"None of the above", "alendronate"=>"Alendronate (Fosamax)", "risedronate"=>"Risedronate (Actonel)", "raloxifene"=>"Raloxifene (Evista)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("10_osteoporosis_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("10_osteoporosis_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "10_osteoporosis_discontinued", $this->indent . "Discontinued:",  array(null=>"", "none"=>"None of the above", "alendronate"=>"Alendronate (Fosamax)", "risedronate"=>"Risedronate (Actonel)", "raloxifene"=>"Raloxifene (Evista)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("10_osteoporosis_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("10_osteoporosis_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "10_osteoporosis_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "10_osteoporosis_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 11
        $this->form->addElement("static", null, "11. Is the participant currently taking any thyroid medications (select all that apply):");
		$this->form->addElement("select", "11_thyroid_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "levothyroxine_sodium"=>"Levothyroxine sodium (Synthroid)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("11_thyroid_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("11_thyroid_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "11_thyroid_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "levothyroxine_sodium"=>"Levothyroxine sodium (Synthroid)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("11_thyroid_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("11_thyroid_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "11_thyroid_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "levothyroxine_sodium"=>"Levothyroxine sodium (Synthroid)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("11_thyroid_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("11_thyroid_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "11_thyroid_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "11_thyroid_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 12
        $this->form->addElement("static", null, "12. Is the participant currently taking any allergy medications (select all that apply):");
		$this->form->addElement("select", "12_allergy_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", /*"diphen_hydramine"=>"Diphen Hydramine (Benadryl)",*/ "loratidine"=>"Loratidine (Claritin)", "fexofenadine"=>"Fexofenadine (Allegra)", "fluticasone_propionate"=>"Fluticasone propionate (Flonase)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("12_allergy_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("12_allergy_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "12_allergy_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", /*"diphen_hydramine"=>"Diphen Hydramine (Benadryl)",*/ "loratidine"=>"Loratidine (Claritin)", "fexofenadine"=>"Fexofenadine (Allegra)", "fluticasone_propionate"=>"Fluticasone propionate (Flonase)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("12_allergy_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("12_allergy_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "12_allergy_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", /*"diphen_hydramine"=>"Diphen Hydramine (Benadryl)",*/ "loratidine"=>"Loratidine (Claritin)", "fexofenadine"=>"Fexofenadine (Allegra)", "fluticasone_propionate"=>"Fluticasone propionate (Flonase)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("12_allergy_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("12_allergy_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "12_allergy_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "12_allergy_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 13
        $this->form->addElement("static", null, "13. Is the participant currently taking any medications for diabetes (select all that apply):");
		$this->form->addElement("select", "13_diabetes_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "glucophage"=>"Glucophage", "glyburide"=>"Glyburide (Diabeta)", "insulin"=>"Insulin", "gliclazide"=>"Gliclazide (Diamicron)", "repaglinide"=>"Repaglinide (GlucoNorm)", "acarbose"=>"Acarbose (Prandase)", "sitabliptin"=>"Sitabliptin (Januvia)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("13_diabetes_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("13_diabetes_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "13_diabetes_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "glucophage"=>"Glucophage", "glyburide"=>"Glyburide (Diabeta)", "insulin"=>"Insulin", "gliclazide"=>"Gliclazide (Diamicron)", "repaglinide"=>"Repaglinide (GlucoNorm)", "acarbose"=>"Acarbose (Prandase)", "sitabliptin"=>"Sitabliptin (Januvia)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("13_diabetes_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("13_diabetes_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "13_diabetes_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "glucophage"=>"Glucophage", "glyburide"=>"Glyburide (Diabeta)", "insulin"=>"Insulin", "gliclazide"=>"Gliclazide (Diamicron)", "repaglinide"=>"Repaglinide (GlucoNorm)", "acarbose"=>"Acarbose (Prandase)", "sitabliptin"=>"Sitabliptin (Januvia)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("13_diabetes_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("13_diabetes_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "13_diabetes_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "13_diabetes_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 14
        $this->form->addElement("static", null, "14. Is the participant currently taking any corticosteroids inhalator (select all that apply):");
		$this->form->addElement("select", "14_corticosteroids_inhalator_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "fluticasone"=>"Fluticasone (Flovent, Flovent Rotadisk)", "budesonide"=>"Budesonide (Pulmicort, Pulmicort turbuhaler, Symbicort)", "beclomethasone"=>"Beclomethasone (Beclovent, Becloforte, Vanceril)", "triamcinolone"=>"Triamcinolone (Azmacort)", "beclomethasone_dipropionate"=>"Beclomethasone Dipropionate (QVAR)", "mometasone_fuorate"=>"Mometasone Fuorate / Formoterol Fumarate Dihydrate (Zenhale)", "fluticasone_propionate"=>"Fluticasone Propionate  (Advair)", "ciclesonide"=>"Ciclesonide (Omnaris)", "beclomethasone_beconase"=>"Beclomethasone (Beconase)", "fusidic_acid"=>"Fusidic acid (Fucidin) (cream)", "hydrocortisone_acetate"=>"Hydrocortisone acetate (Uremol HC, HemCort, Anusol)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("14_corticosteroids_inhalator_su_other", $this->indent . $this->indent . "Other SU inhalator (specify):", array("14_corticosteroids_inhalator_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "14_corticosteroids_inhalator_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "fluticasone"=>"Fluticasone (Flovent, Flovent Rotadisk)", "budesonide"=>"Budesonide (Pulmicort, Pulmicort turbuhaler, Symbicort)", "beclomethasone"=>"Beclomethasone (Beclovent, Becloforte, Vanceril)", "triamcinolone"=>"Triamcinolone (Azmacort)", "beclomethasone_dipropionate"=>"Beclomethasone Dipropionate (QVAR)", "mometasone_fuorate"=>"Mometasone Fuorate / Formoterol Fumarate Dihydrate (Zenhale)", "fluticasone_propionate"=>"Fluticasone Propionate  (Advair)", "ciclesonide"=>"Ciclesonide (Omnaris)", "beclomethasone_beconase_beconase"=>"Beclomethasone (Beconase)", "fusidic_acid"=>"Fusidic acid (Fucidin) (cream)", "hydrocortisone_acetate"=>"Hydrocortisone acetate (Uremol HC, HemCort, Anusol)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("14_corticosteroids_inhalator_prn_other", $this->indent . $this->indent . "Other PRN inhalator (specify):", array("14_corticosteroids_inhalator_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "14_corticosteroids_inhalator_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "fluticasone"=>"Fluticasone (Flovent, Flovent Rotadisk)", "budesonide"=>"Budesonide (Pulmicort, Pulmicort turbuhaler, Symbicort)", "beclomethasone"=>"Beclomethasone (Beclovent, Becloforte, Vanceril)", "triamcinolone"=>"Triamcinolone (Azmacort)", "beclomethasone_dipropionate"=>"Beclomethasone Dipropionate (QVAR)", "mometasone_fuorate"=>"Mometasone Fuorate / Formoterol Fumarate Dihydrate (Zenhale)", "fluticasone_propionate"=>"Fluticasone Propionate  (Advair)", "ciclesonide"=>"Ciclesonide (Omnaris)", "beclomethasone_beconase"=>"Beclomethasone (Beconase)", "fusidic_acid"=>"Fusidic acid (Fucidin) (cream)", "hydrocortisone_acetate"=>"Hydrocortisone acetate (Uremol HC, HemCort, Anusol)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("14_corticosteroids_inhalator_discontinued_other", $this->indent . $this->indent . "Other discontinued inhalator (specify):", array("14_corticosteroids_inhalator_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "14_corticosteroids_inhalator_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "14_corticosteroids_inhalator_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 15
        $this->form->addElement("static", null, "15. Is the participant currently taking any anxiolytics/Benzodiazepines (select all that apply):");
		$this->form->addElement("select", "15_anxiolytics_benzodiazepines_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "lorazepam"=>"Lorazepam (Ativan)", "temazepam"=>"Témazépam (Restoril)", "triazolam"=>"Triazolam (Halcion)", "clonazepam"=>"Clonazepam (Rivotril, Klonopin)", "alprazolam"=>"Alprazolam (Xanax)", "oxazepam"=>"Oxazepam (Serax)", "nitrazepam"=>"Nitrazepam (Mogadon)", "bromazepam"=>"Bromazepam (Lectopam)", "chlordiazepoxide"=>"Chlordiazepoxide (Librium)", "diazepam"=>"Diazepam (Valium)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("15_anxiolytics_benzodiazepines_su_other", $this->indent . $this->indent . "Other SU anxiolytics/Benzodiazepines (specify):", array("15_anxiolytics_benzodiazepines_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "15_anxiolytics_benzodiazepines_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "lorazepam"=>"Lorazepam (Ativan)", "temazepam"=>"Témazépam (Restoril)", "triazolam"=>"Triazolam (Halcion)", "clonazepam"=>"Clonazepam (Rivotril, Klonopin)", "alprazolam"=>"Alprazolam (Xanax)", "oxazepam"=>"Oxazepam (Serax)", "nitrazepam"=>"Nitrazepam (Mogadon)", "bromazepa"=>"Bromazepam (Lectopam)", "chlordiazepoxide"=>"Chlordiazepoxide (Librium)", "diazepam"=>"Diazepam (Valium)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("15_anxiolytics_benzodiazepines_prn_other", $this->indent . $this->indent . "Other PRN anxiolytics/Benzodiazepines (specify):", array("15_anxiolytics_benzodiazepines_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "15_anxiolytics_benzodiazepines_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "lorazepam"=>"Lorazepam (Ativan)", "temazepam"=>"Temazepam (Restoril)", "triazolam"=>"Triazolam (Halcion)", "clonazepam"=>"Clonazepam (Rivotril, Klonopin)", "alprazolam"=>"Alprazolam (Xanax)", "oxazepam"=>"Oxazepam (Serax)", "nitrazepam"=>"Nitrazepam (Mogadon)", "bromazepa"=>"Bromazepam (Lectopam)", "chlordiazepoxide"=>"Chlordiazepoxide (Librium)", "diazepam"=>"Diazepam (Valium)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("15_anxiolytics_benzodiazepines_discontinued_other", $this->indent . $this->indent . "Other discontinued anxiolytics/Benzodiazepines (specify):", array("15_anxiolytics_benzodiazepines_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "15_anxiolytics_benzodiazepines_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "15_anxiolytics_benzodiazepines_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 16
        $this->form->addElement("static", null, "16. Is the participant currently taking any antidepressants/Selective Serotonin Reuptake Inhibitors (SSRI) (select all that apply):");
		$this->form->addElement("select", "16_antidepressants_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "venlafaxine"=>"Venlafaxine (Effexor)", "citalopram"=>"Citalopram (Celexa)", "paroxetine"=>"Paroxetine (Paxil)", "sertaline"=>"Sertaline (Zoloft)", "bupropion"=>"Bupropion (Wellbutrin)", "mirtazipine"=>"Mirtazipine (Remeron)", "fluoxetine"=>"Fluoxetine (Prozac)", "duloxetine"=>"Duloxetine (Cymbalta)", "escitalopram"=>"Escitalopram (Cipralex)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("16_antidepressants_su_other", $this->indent . $this->indent . "Other SU antidepressants (specify):", array("16_antidepressants_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "16_antidepressants_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "venlafaxine"=>"Venlafaxine (Effexor)", "citalopram"=>"Citalopram (Celexa)", "paroxetine"=>"Paroxetine (Paxil)", "sertaline"=>"Sertaline (Zoloft)", "bupropion"=>"Bupropion (Wellbutrin)", "mirtazipine"=>"Mirtazipine (Remeron)", "fluoxetine"=>"Fluoxetine (Prozac)", "duloxetine"=>"Duloxetine (Cymbalta)", "escitalopram"=>"Escitalopram (Cipralex)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("16_antidepressants_prn_other", $this->indent . $this->indent . "Other PRN antidepressants (specify):", array("16_antidepressants_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "16_antidepressants_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "venlafaxine"=>"Venlafaxine (Effexor)", "citalopram"=>"Citalopram (Celexa)", "paroxetine"=>"Paroxetine (Paxil)", "sertaline"=>"Sertaline (Zoloft)", "bupropion"=>"Bupropion (Wellbutrin)", "mirtazipine"=>"Mirtazipine (Remeron)", "fluoxetine"=>"Fluoxetine (Prozac)", "duloxetine"=>"Duloxetine (Cymbalta)", "escitalopram"=>"Escitalopram (Cipralex)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("16_antidepressants_discontinued_other", $this->indent . $this->indent . "Other discontinued antidepressants (specify):", array("16_antidepressants_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "16_antidepressants_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "16_antidepressants_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 17
        $this->form->addElement("static", null, "17. Is the participant currently taking any Alpha 1A receptor antagonists/5�-reductase inhibitors/benign prostatic hyperplasia (select all that apply):");
		$this->form->addElement("select", "17_alpha_a1_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "tamsulosine"=>"Tamsulosine (Flomax)", "finasteride"=>"Finasteride (Proscar)", "dutasteride"=>"Dutasteride (Avodart)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("17_alpha_a1_su_other", $this->indent . $this->indent . "Other SU Alpha 1A receptor antagonists (specify):", array("17_alpha_a1_su{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "17_alpha_a1_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "tamsulosine"=>"Tamsulosine (Flomax)", "finasteride"=>"Finasteride (Proscar)", "dutasteride"=>"Dutasteride (Avodart)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("17_alpha_a1_prn_other", $this->indent . $this->indent . "Other PRN Alpha 1A receptor antagonists (specify):", array("17_alpha_a1_prn{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "17_alpha_a1_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "tamsulosine"=>"Tamsulosine (Flomax)", "finasteride"=>"Finasteride (Proscar)", "dutasteride"=>"Dutasteride (Avodart)", "other"=>"Other", "not_answered"=>"Not Answered"), array("multiple"));
		$this->addTextAreaElement("17_alpha_a1_discontinued_other", $this->indent . $this->indent . "Other discontinued Alpha 1A receptor antagonists (specify):", array("17_alpha_a1_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
                $this->form->addElement("static", "17_alpha_a1_su_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "17_alpha_a1_prn_at_this_timepoint", $this->indent . "PRN at this timepoint:");

        //q. 18
		$this->addTextAreaElement("18_su_other", "18. Is the participant is taking any other SU medications/supplements (specify):", array("18_su_other{@}=={@}NEVER_REQUIRED"));
		$this->addTextAreaElement("18_prn_other", $this->indent . "Is the participant is taking any other PRN medications/supplements (specify):", array("18_prn_other{@}=={@}NEVER_REQUIRED"));
		$this->addTextAreaElement("18_discontinued_other", $this->indent . "Has the participant discontinued any other medications/supplements (specify):", array("18_discontinued_other{@}=={@}NEVER_REQUIRED"));
                $this->form->addElement("static", "18_su_other_at_this_timepoint", $this->indent . "SU at this timepoint:");
                $this->form->addElement("static", "18_prn_other_at_this_timepoint", $this->indent . "PRN at this timepoint:");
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

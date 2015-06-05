<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_f3 extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $sessionID;
    var $timepoint;
    var $scoreLabels = array(
           "compliance_evaluation",
           "behavioral_compliance_evaluation"
           );

    var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");

    /*
       INSERT INTO test_names VALUES ('', 'f3', 'Follow-up visit (3mo)', '0', '1', NULL);

       INSERT INTO instrument_subtests VALUES('', 'f3', 'f3_page1', 'Follow-up visit (3mo)', 1);

       INSERT INTO test_battery VALUES ('', 'f3', '15000', '33000', 'Y', 'Visit', NULL, 'f3', '2');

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
        $this->testName = "f3";           // test_names.Test_name
        $this->table = 'f3';              // name of database table corresponding to instrument
        // data keyed by commentID
        $this->commentID = $commentID;

        //The array of dates/timestamps to convert to database dates/timestamps
        //Any HTML_Quickform date elements must be listed here
        $this->dateTimeFields=array('Date_taken', '2_med1_start', '2_med2_start', '2_med3_start', '2_med4_start', '2_med5_start', '2_med1_stop', '2_med2_stop', '2_med3_stop', '2_med4_stop', '2_med5_stop');

        //The array of selects with multiple answers allowed
        //Any HTML_Quickform multiple selects must be listed here
        $this->_selectMultipleElements = array("2_a_pain_relievers_su", "2_a_pain_relievers_prn", "2_a_pain_relievers_discontinued", "2_b_histamine_su", "2_b_histamine_prn", "2_b_histamine_discontinued", "2_c_anticoagulant_su", "2_c_anticoagulant_prn", "2_c_anticoagulant_discontinued", "2_d_corticosteroids_su", "2_d_corticosteroids_prn", "2_d_corticosteroids_discontinued", "2_e_reductase_inhibitors_su", "2_e_reductase_inhibitors_prn", "2_e_reductase_inhibitors_discontinued", "2_f_cardiovascular_su", "2_f_cardiovascular_prn", "2_f_cardiovascular_discontinued", "2_g_hormone_replacement_su", "2_g_hormone_replacement_prn", "2_g_hormone_replacement_discontinued", "2_h_vitamins_su", "2_h_vitamins_prn", "2_h_vitamins_discontinued", "2_i_supplements_su", "2_i_supplements_prn", "2_i_supplements_discontinued", "2_j_osteoporosis_su", "2_j_osteoporosis_prn", "2_j_osteoporosis_discontinued", "2_k_thyroid_su", "2_k_thyroid_prn", "2_k_thyroid_discontinued", "2_l_allergy_su", "2_l_allergy_prn", "2_l_allergy_discontinued", "2_m_diabetes_su", "2_m_diabetes_prn", "2_m_diabetes_discontinued", "2_n_corticosteroids_inhalator_su", "2_n_corticosteroids_inhalator_prn", "2_n_corticosteroids_inhalator_discontinued", "2_o_anxiolytics_benzodiazepines_su", "2_o_anxiolytics_benzodiazepines_prn", "2_o_anxiolytics_benzodiazepines_discontinued", "2_p_antidepressants_su", "2_p_antidepressants_prn", "2_p_antidepressants_discontinued", "2_q_alpha_a1_su", "2_q_alpha_a1_prn", "2_q_alpha_a1_discontinued");

        $this->localDefaults = array_merge($this->localDefaults, array("age_death_header"=>"Age at death:", "age_onset_header"=>"Age of onset:"));

        $db =& Database::singleton();
        $this->sessionID = $_REQUEST['sessionID'];

        // required fields for data entry completion status

//differentiating PRE vs NAP form
	$visit_label = $db->pselectOne("SELECT Visit_label from session where ID =:sid", array("sid"=>$this->sessionID));
	if ($visit_label != 'PREFU12' && $visit_label != 'PREFU24') {
        	$this->_requiredElements = array('Examiner', '1_hospitalization','3_medical_questionnaire_a');
	} else if ($visit_label == 'PREFU12' || $visit_label == 'PREFU24') {
        	$this->_requiredElements = array('Examiner', '1_hospitalization','4_new_symptoms');
	}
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
        if(ereg("f3(_page[0-9]+)",$this->page,$matches)){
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
        $this->form->addElement('header', 'instrument_title', "Follow-up Visit (" .substr($this->timepoint, 1, 1). "mo)");
        $this->form->addElement("static", null, "</br>");


        // automatically adds examiner & date of administration
        $this->_addMetadataFields();
        $this->form->addElement("static", null, "</br>");


    }

    function _page1(){

        $this->form->addElement("header", null, "Follow-up Visit (" .substr($this->timepoint, 1, 1). "mo) 1");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "1_hospitalization", "1. Since the date of the last visit, has the participant been hospitalized?", $this->yesNo);

        $this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form </i>");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "2_medication_changes", "2. Since the date of the last visit, were there changes in the participant's current medication?", $this->yesNo); 
        $this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form (if required) and/or indicate changes:</i>");
        $this->form->addElement("static", null, "</br>");

        //q. a
        $this->form->addElement("static", null, "a. Is the participant currently taking any non-steroidal anti-inflammatory, pain relieving, or aspirin-containing medications (select all that apply):");
        $this->form->addElement("select", "2_a_pain_relievers_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "acetaminophen"=>"Acetaminophen (Tylenol)", "acetylsalicylic_acid"=>"Acetylsalicylic Acid (Entrophen, Aspirin)", "celecoxib"=>"Celecoxib (Celebrex)", "ibuprofen"=>"Ibuprofen (Advil, Motrin)", "indomethacin"=>"Indomethacin (Indocid)", "naproxen"=>"Naproxen (Naprosyn, Aleve)", "diclofenac"=>"Diclofenac (Voltaren)", "meloxicam"=>"Meloxicam (Mobicox)", "diclofenac_sodique"=>"Diclofenac sodique - misoprostol (Arthrotec)", "piroxicam"=>"Piroxicam (Feldene)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_a_pain_relievers_su_other", $this->indent . $this->indent . "Other SU (specify):", array("2_a_pain_relievers_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_a_pain_relievers_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "acetaminophen"=>"Acetaminophen (Tylenol)", "acetylsalicylic_acid"=>"Acetylsalicylic Acid (Entrophen, Aspirin)", "celecoxib"=>"Celecoxib (Celebrex)", "ibuprofen"=>"Ibuprofen (Advil, Motrin)", "indomethacin"=>"Indomethacin (Indocid)", "naproxen"=>"Naproxen (Naprosyn, Aleve)", "diclofenac"=>"Diclofenac (Voltaren)", "meloxicam"=>"Meloxicam (Mobicox)", "diclofenac_sodique"=>"Diclofenac sodique - misoprostol (Arthrotec)", "piroxicam"=>"Piroxicam (Feldene)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_a_pain_relievers_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("2_a_pain_relievers_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_a_pain_relievers_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "acetaminophen"=>"Acetaminophen (Tylenol)", "acetylsalicylic_acid"=>"Acetylsalicylic Acid (Entrophen, Aspirin)", "celecoxib"=>"Celecoxib (Celebrex)", "ibuprofen"=>"Ibuprofen (Advil, Motrin)", "indomethacin"=>"Indomethacin (Indocid)", "naproxen"=>"Naproxen (Naprosyn, Aleve)", "diclofenac"=>"Diclofenac (Voltaren)", "meloxicam"=>"Meloxicam (Mobicox)", "diclofenac_sodique"=>"Diclofenac sodique - misoprostol (Arthrotec)", "piroxicam"=>"Piroxicam (Feldene)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_a_pain_relievers_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("2_a_pain_relievers_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. b
        $this->form->addElement("static", null, "b. Is the participant currently taking any histamine H2 receptor antagonist/other gastrointestinal medications (select all that apply):");
        $this->form->addElement("select", "2_b_histamine_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above","cimetidine"=>"Cimetidine (Tagamet)", "famotidine"=>"Famotidine (Pepcid)", "lansoprazole"=>"Lansoprazole (Prevacid)", "omeprazole"=>"Omeprazole (Losec)", "ranitidine"=>"Ranitidine (Zantac)", "nexium"=>"Nexium", "patoprazole"=>"Pantoprazole (Pantoloc)", "tums"=>"Tums", "mylanta"=>"Mylanta", "maalox"=>"Maalox", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_b_histamine_su_other", $this->indent . $this->indent . "Other SU (specify):", array("2_b_histamine_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_b_histamine_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above","cimetidine"=>"Cimetidine (Tagamet)", "famotidine"=>"Famotidine (Pepcid)", "lansoprazole"=>"Lansoprazole (Prevacid)", "omeprazole"=>"Omeprazole (Losec)", "ranitidine"=>"Ranitidine (Zantac)", "nexium"=>"Nexium", "patoprazole"=>"Pantoprazole (Pantoloc)", "tums"=>"Tums", "mylanta"=>"Mylanta", "maalox"=>"Maalox", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_b_histamine_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("2_b_histamine_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_b_histamine_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above","cimetidine"=>"Cimetidine (Tagamet)", "famotidine"=>"Famotidine (Pepcid)", "lansoprazole"=>"Lansoprazole (Prevacid)", "omeprazole"=>"Omeprazole (Losec)", "ranitidine"=>"Ranitidine (Zantac)", "nexium"=>"Nexium", "patoprazole"=>"Pantoprazole (Pantoloc)", "tums"=>"Tums", "mylanta"=>"Mylanta", "maalox"=>"Maalox", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_b_histamine_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("2_b_histamine_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. c
        $this->form->addElement("static", null, "c. Is the participant currently taking any anticoagulant/antiplatelet medications (select all that apply):");
        $this->form->addElement("select", "2_c_anticoagulant_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "clopidogrel"=>"Clopidogrel (Plavix)", "heparin"=>"Heparin", "warfarin"=>"Warfarin (Coumadin)", "dipyridamole"=>"Dipyridamole (Aggrenox)", "ticlopidine"=>"Ticlopidine (Ticlid)", "dabigatran"=>"Dabigatran etexilate (Pradax)", " acenocoumaral"=>"Acenocoumaral (Sintrom)", "enoxaparin"=>"Enoxaparin (Lovenox)", "dalteparin"=>"Dalteparin (Fragmin)", "rivaroxaban"=>"Rivaroxaban (Xarelto)",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_c_anticoagulant_su_other", $this->indent . $this->indent . "Other SU (specify):", array("2_c_anticoagulant_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_c_anticoagulant_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "clopidogrel"=>"Clopidogrel (Plavix)", "heparin"=>"Heparin", "warfarin"=>"Warfarin (Coumadin)", "dipyridamole"=>"Dipyridamole (Aggrenox)", "ticlopidine"=>"Ticlopidine (Ticlid)", "dabigatran"=>"Dabigatran etexilate (Pradax)", " acenocoumaral"=>"Acenocoumaral (Sintrom)", "enoxaparin"=>"Enoxaparin (Lovenox)", "dalteparin"=>"Dalteparin (Fragmin)", "rivaroxaban"=>"Rivaroxaban (Xarelto)",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_c_anticoagulant_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("2_c_anticoagulant_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_c_anticoagulant_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "clopidogrel"=>"Clopidogrel (Plavix)", "heparin"=>"Heparin", "warfarin"=>"Warfarin (Coumadin)", "dipyridamole"=>"Dipyridamole (Aggrenox)", "ticlopidine"=>"Ticlopidine (Ticlid)", "dabigatran"=>"Dabigatran etexilate (Pradax)", " acenocoumaral"=>"Acenocoumaral (Sintrom)", "enoxaparin"=>"Enoxaparin (Lovenox)", "dalteparin"=>"Dalteparin (Fragmin)", "rivaroxaban"=>"Rivaroxaban (Xarelto)",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_c_anticoagulant_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("2_c_anticoagulant_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. d
        $this->form->addElement("static", null, "d. Is the participant currently taking any systemic corticosteroids (select all that apply):");
        $this->form->addElement("select", "2_d_corticosteroids_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "betamethasone"=>"Betamethasone sodium (Celestone)", "cortisol"=>"Cortisol", "cortisone"=>"Cortisone", "dexamethasone"=>"Dexamethasone (Decadron)", "hydrocortisone"=>"Hydrocortisone (Hydrocortone)", "methylprednisolone"=>"Methylprednisolone (Solu-medrol)", "prednisone"=>"Prednisone", "prednisolone"=>"Prednisolone (Prelone)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_d_corticosteroids_su_other", $this->indent . $this->indent . "Other SU (specify):", array("2_d_corticosteroids_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_d_corticosteroids_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "betamethasone"=>"Betamethasone sodium (Celestone)", "cortisol"=>"Cortisol", "cortisone"=>"Cortisone", "dexamethasone"=>"Dexamethasone (Decadron)", "hydrocortisone"=>"Hydrocortisone (Hydrocortone)", "methylprednisolone"=>"Methylprednisolone (Solu-medrol)", "prednisone"=>"Prednisone", "prednisolone"=>"Prednisolone (Prelone)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_d_corticosteroids_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("2_d_corticosteroids_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_d_corticosteroids_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "betamethasone"=>"Betamethasone sodium (Celestone)", "cortisol"=>"Cortisol", "cortisone"=>"Cortisone", "dexamethasone"=>"Dexamethasone (Decadron)", "hydrocortisone"=>"Hydrocortisone (Hydrocortone)", "methylprednisolone"=>"Methylprednisolone (Solu-medrol)", "prednisone"=>"Prednisone", "prednisolone"=>"Prednisolone (Prelone)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_d_corticosteroids_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("2_d_corticosteroids_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. e
        $this->form->addElement("static", null, "e. Is the participant currently taking any HMG-CO A reductase inhibitors (Statins) (select all that apply):");
        $this->form->addElement("select", "2_e_reductase_inhibitors_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "atorvastatin_calcium"=>"Atorvastatin calcium (Lipitor)", "simvastatin"=>"Simvastatin (Zocor)", "pravastatin_sodium"=>"Pravastatin sodium (Pravachol)", "lovastatin"=>"Lovastatin (Mevacor)", "fluvastatin_sodium"=>"Fluvastatin sodium (Lescol)", /*"lovastatin2"=>"Lovastatin (Advicor)",*/ "fenofibrate"=>"Fenofibrate (Tricor)", "cholestyramine"=>"Cholestyramine (Questran)", "gemfibrozil"=>"Gemfibrozil (Lopid)", "rosuvastatin"=>"Rosuvastatin (Crestor)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_e_reductase_inhibitors_su_other", $this->indent . $this->indent . "Other SU (specify):", array("2_e_reductase_inhibitors_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_e_reductase_inhibitors_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "atorvastatin_calcium"=>"Atorvastatin calcium (Lipitor)", "simvastatin"=>"Simvastatin (Zocor)", "pravastatin_sodium"=>"Pravastatin sodium (Pravachol)", "lovastatin"=>"Lovastatin (Mevacor)", "fluvastatin_sodium"=>"Fluvastatin sodium (Lescol)", /*"lovastatin2"=>"Lovastatin (Advicor)",*/ "fenofibrate"=>"Fenofibrate (Tricor)", "cholestyramine"=>"Cholestyramine (Questran)", "gemfibrozil"=>"Gemfibrozil (Lopid)", "rosuvastatin"=>"Rosuvastatin (Crestor)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_e_reductase_inhibitors_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("2_e_reductase_inhibitors_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_e_reductase_inhibitors_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "atorvastatin_calcium"=>"Atorvastatin calcium (Lipitor)", "simvastatin"=>"Simvastatin (Zocor)", "pravastatin_sodium"=>"Pravastatin sodium (Pravachol)", "lovastatin"=>"Lovastatin (Mevacor)", "fluvastatin_sodium"=>"Fluvastatin sodium (Lescol)", /*"lovastatin2"=>"Lovastatin (Advicor)",*/ "fenofibrate"=>"Fenofibrate (Tricor)", "cholestyramine"=>"Cholestyramine (Questran)", "gemfibrozil"=>"Gemfibrozil (Lopid)", "rosuvastatin"=>"Rosuvastatin (Crestor)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_e_reductase_inhibitors_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("2_e_reductase_inhibitors_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. f
        $this->form->addElement("static", null, "f. Is the participant currently taking any cardiovascular/antihypertensive medications (select all that apply):");
        $this->form->addElement("select", "2_f_cardiovascular_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "amlodipine_besylate"=>"Amlodipine besylate (Norvasc)", "atenol"=>"Atenolol (Tenormin)", "captopril"=>"Captopril (Capoten)", "clonidine"=>"Clonidine (Catapress)", "digoxin"=>"Digoxin (Lanoxin)", "diltiazem"=>"Diltiazem (Cardizem)", "doxazosin"=>"Doxazosin (Cardura)", "enalapril"=>"Enalapril (Vasotec)", "felodipine"=>"Felodipine (Plendil)", "furosemide"=>"Furosemide (Lasix)", "hydrochlorothiazide"=>"Hydrochlorothiazide (Hydrodiuril)", "hydrochlorothiazide_triamterene"=>"Hydrochlorothiazide+triamterene (Diazyde)", "lisinopril"=>"Lisinopril (Prinivil, Zestril)", "lozartan_potassium"=>"Lozartan potassium (Cozaar)", "lozartan_potassium_hydrochlorothiazide"=>"Lozartan potassium with hydrochlorothiazide (Hyzaar)", "metoprolol"=>"Metoprolol (Lopressor)", "nifedipine"=>"Nifedipine (Procardia, Adalat)", "propanolol"=>"Propanolol (Inderal)", "quinapril"=>"Quinapril (Accupril)", "terazosin"=>"Terazosin (Hytrin)", "valsartan"=>"Valsartan (Diovan)", "candesartan"=>"Candesartan (Atacand)", "verapamil"=>"Verapamil (Isoptin)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_f_cardiovascular_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("2_f_cardiovascular_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_f_cardiovascular_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "amlodipine_besylate"=>"Amlodipine besylate (Norvasc)", "atenol"=>"Atenolol (Tenormin)", "captopril"=>"Captopril (Capoten)", "clonidine"=>"Clonidine (Catapress)", "digoxin"=>"Digoxin (Lanoxin)", "diltiazem"=>"Diltiazem (Cardizem)", "doxazosin"=>"Doxazosin (Cardura)", "enalapril"=>"Enalapril (Vasotec)", "felodipine"=>"Felodipine (Plendil)", "furosemide"=>"Furosemide (Lasix)", "hydrochlorothiazide"=>"Hydrochlorothiazide (Hydrodiuril)", "hydrochlorothiazide_triamterene"=>"Hydrochlorothiazide+triamterene (Diazyde)", "lisinopril"=>"Lisinopril (Prinivil, Zestril)", "lozartan_potassium"=>"Lozartan potassium (Cozaar)", "lozartan_potassium_hydrochlorothiazide"=>"Lozartan potassium with hydrochlorothiazide (Hyzaar)", "metoprolol"=>"Metoprolol (Lopressor)", "nifedipine"=>"Nifedipine (Procardia, Adalat)", "propanolol"=>"Propanolol (Inderal)", "quinapril"=>"Quinapril (Accupril)", "terazosin"=>"Terazosin (Hytrin)", "valsartan"=>"Valsartan (Diovan)", "candesartan"=>"Candesartan (Atacand)", "verapamil"=>"Verapamil (Isoptin)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_f_cardiovascular_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("2_f_cardiovascular_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_f_cardiovascular_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "amlodipine_besylate"=>"Amlodipine besylate (Norvasc)", "atenol"=>"Atenolol (Tenormin)", "captopril"=>"Captopril (Capoten)", "clonidine"=>"Clonidine (Catapress)", "digoxin"=>"Digoxin (Lanoxin)", "diltiazem"=>"Diltiazem (Cardizem)", "doxazosin"=>"Doxazosin (Cardura)", "enalapril"=>"Enalapril (Vasotec)", "felodipine"=>"Felodipine (Plendil)", "furosemide"=>"Furosemide (Lasix)", "hydrochlorothiazide"=>"Hydrochlorothiazide (Hydrodiuril)", "hydrochlorothiazide_triamterene"=>"Hydrochlorothiazide+triamterene (Diazyde)", "lisinopril"=>"Lisinopril (Prinivil, Zestril)", "lozartan_potassium"=>"Lozartan potassium (Cozaar)", "lozartan_potassium_hydrochlorothiazide"=>"Lozartan potassium with hydrochlorothiazide (Hyzaar)", "metoprolol"=>"Metoprolol (Lopressor)", "nifedipine"=>"Nifedipine (Procardia, Adalat)", "propanolol"=>"Propanolol (Inderal)", "quinapril"=>"Quinapril (Accupril)", "terazosin"=>"Terazosin (Hytrin)", "valsartan"=>"Valsartan (Diovan)", "candesartan"=>"Candesartan (Atacand)", "verapamil"=>"Verapamil (Isoptin)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_f_cardiovascular_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("2_f_cardiovascular_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. g
        $this->form->addElement("static", null, "g. Is the participant currently taking any oestrogen or hormone replacement therapy or selective oestrogens receptor modulators (select all that apply):");
        $this->form->addElement("select", "2_g_hormone_replacement_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "conjugated_oestrogens"=>"Conjugated oestrogens (Premarin)", "raloxifene"=>"Raloxifene (Evista)", "tamoxifen"=>"Tamoxifen (Tamofen, Nolvadex)", "medroxyprogesteron_acetate"=>"Medroxyprogesteron acetate (Provera)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_g_hormone_replacement_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("2_g_hormone_replacement_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_g_hormone_replacement_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "conjugated_oestrogens"=>"Conjugated oestrogens (Premarin)", "raloxifene"=>"Raloxifene (Evista)", "tamoxifen"=>"Tamoxifen (Tamofen, Nolvadex)", "medroxyprogesteron_acetate"=>"Medroxyprogesteron acetate (Provera)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_g_hormone_replacement_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("2_g_hormone_replacement_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_g_hormone_replacement_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "conjugated_oestrogens"=>"Conjugated oestrogens (Premarin)", "raloxifene"=>"Raloxifene (Evista)", "tamoxifen"=>"Tamoxifen (Tamofen, Nolvadex)", "medroxyprogesteron_acetate"=>"Medroxyprogesteron acetate (Provera)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_g_hormone_replacement_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("2_g_hormone_replacement_discontinued{@}=={@}other"), "This field is required if you specified 'other'");


        //q. h
        $this->form->addElement("static", null, "h. Is the participant currently taking any vitamins (select all that apply):");
        $this->form->addElement("select", "2_h_vitamins_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "multivitamins"=>"Multivitamins", "vit_b"=>"Vitamin B (any)", "vit_c"=>"Vitamin C", "vit_d"=>"Vitamin D", "vit_e"=>"Vitamin E", "vit_k"=>"Vitamin K", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->form->addElement("select", "2_h_vitamins_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "multivitamins"=>"Multivitamins", "vit_b"=>"Vitamin B (any)", "vit_c"=>"Vitamin C", "vit_d"=>"Vitamin D", "vit_e"=>"Vitamin E", "vit_k"=>"Vitamin K", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->form->addElement("select", "2_h_vitamins_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "multivitamins"=>"Multivitamins", "vit_b"=>"Vitamin B (any)", "vit_c"=>"Vitamin C", "vit_d"=>"Vitamin D", "vit_e"=>"Vitamin E", "vit_k"=>"Vitamin K", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        //      $this->addTextAreaElement("8_vitamins_other", $this->indent . "Other vitamins (specify):", array("8_vitamins{@}=={@}other"), "This field is required if you specified 'other'");

        //q. i
        $this->form->addElement("static", null, "i. Is the participant currently taking any supplements (select all that apply):");
        $this->form->addElement("select", "2_i_supplements_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "beta_carotene"=>"Beta-carotene", "calcium"=>"Calcium (any form)", "chondroitin"=>"Chondroitin", "cod_liver_oil"=>"Cod liver oil", "echinacea"=>"Echinacea", "fish_oil"=>"Fish oil", "flax_seed_oil"=>"Flax seed oil", "garlic"=>"Garlic", "gingko_biloba"=>"Gingko biloba", "glucosamine"=>"Glucosamine (any form)", "iron"=>"Iron", "magnesium"=>"Magnesium", "potassium"=>"Potassium (any form)", "selenium"=>"Selenium", "zinc"=>"Zinc", "coenzyme_q10"=>"Coenzyme Q10", "folic_acid"=>"Folic acid",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_i_supplements_su_other", $this->indent . $this->indent . "Other SU supplement (specify):", array("2_i_supplements_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_i_supplements_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "beta_carotene"=>"Beta-carotene", "calcium"=>"Calcium (any form)", "chondroitin"=>"Chondroitin", "cod_liver_oil"=>"Cod liver oil", "echinacea"=>"Echinacea", "fish_oil"=>"Fish oil", "flax_seed_oil"=>"Flax seed oil", "garlic"=>"Garlic", "gingko_biloba"=>"Gingko biloba", "glucosamine"=>"Glucosamine (any form)", "iron"=>"Iron", "magnesium"=>"Magnesium", "potassium"=>"Potassium (any form)", "selenium"=>"Selenium", "zinc"=>"Zinc", "coenzyme_q10"=>"Coenzyme Q10", "folic_acid"=>"Folic acid",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_i_supplements_prn_other", $this->indent . $this->indent . "Other PRN supplement (specify):", array("2_i_supplements_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_i_supplements_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "beta_carotene"=>"Beta-carotene", "calcium"=>"Calcium (any form)", "chondroitin"=>"Chondroitin", "cod_liver_oil"=>"Cod liver oil", "echinacea"=>"Echinacea", "fish_oil"=>"Fish oil", "flax_seed_oil"=>"Flax seed oil", "garlic"=>"Garlic", "gingko_biloba"=>"Gingko biloba", "glucosamine"=>"Glucosamine (any form)", "iron"=>"Iron", "magnesium"=>"Magnesium", "potassium"=>"Potassium (any form)", "selenium"=>"Selenium", "zinc"=>"Zinc", "coenzyme_q10"=>"Coenzyme Q10", "folic_acid"=>"Folic acid",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_i_supplements_discontinued_other", $this->indent . $this->indent . "Other discontinued supplement (specify):", array("2_i_supplements_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. j
        $this->form->addElement("static", null, "j. Is the participant currently taking any osteoporosis medications (select all that apply):");
        $this->form->addElement("select", "2_j_osteoporosis_su", $this->indent . "Sustained Use (SU):",  array(null=>"", "none"=>"None of the above", "alendronate"=>"Alendronate (Fosamax)", "risedronate"=>"Risedronate (Actonel)", "raloxifene"=>"Raloxifene (Evista)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_j_osteoporosis_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("2_j_osteoporosis_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_j_osteoporosis_prn", $this->indent . "Per-need Use (PRN):",  array(null=>"", "none"=>"None of the above", "alendronate"=>"Alendronate (Fosamax)", "risedronate"=>"Risedronate (Actonel)", "raloxifene"=>"Raloxifene (Evista)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_j_osteoporosis_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("2_j_osteoporosis_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_j_osteoporosis_discontinued", $this->indent . "Discontinued:",  array(null=>"", "none"=>"None of the above", "alendronate"=>"Alendronate (Fosamax)", "risedronate"=>"Risedronate (Actonel)", "raloxifene"=>"Raloxifene (Evista)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_j_osteoporosis_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("2_j_osteoporosis_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("static", null, "</br>");

    }

    function _page2(){

        $this->form->addElement("header", null, "Follow-up Visit (" .substr($this->timepoint, 1, 1). "mo) 2");
        $this->form->addElement("static", null, "</br>");

        //q. k
        $this->form->addElement("static", null, "k. Is the participant currently taking any thyroid medications (select all that apply):");
        $this->form->addElement("select", "2_k_thyroid_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "levothyroxine_sodium"=>"Levothyroxine sodium (Synthroid)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_k_thyroid_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("2_k_thyroid_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_k_thyroid_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "levothyroxine_sodium"=>"Levothyroxine sodium (Synthroid)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_k_thyroid_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("2_k_thyroid_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_k_thyroid_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "levothyroxine_sodium"=>"Levothyroxine sodium (Synthroid)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_k_thyroid_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("2_k_thyroid_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. l
        $this->form->addElement("static", null, "l. Is the participant currently taking any allergy medications (select all that apply):");
        $this->form->addElement("select", "2_l_allergy_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", /*"diphen_hydramine"=>"Diphen Hydramine (Benadryl)",*/ "loratidine"=>"Loratidine (Claritin)", "fexofenadine"=>"Fexofenadine (Allegra)", "fluticasone_propionate"=>"Fluticasone propionate (Flonase)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_l_allergy_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("2_l_allergy_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_l_allergy_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", /*"diphen_hydramine"=>"Diphen Hydramine (Benadryl)",*/ "loratidine"=>"Loratidine (Claritin)", "fexofenadine"=>"Fexofenadine (Allegra)", "fluticasone_propionate"=>"Fluticasone propionate (Flonase)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_l_allergy_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("2_l_allergy_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_l_allergy_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", /*"diphen_hydramine"=>"Diphen Hydramine (Benadryl)",*/ "loratidine"=>"Loratidine (Claritin)", "fexofenadine"=>"Fexofenadine (Allegra)", "fluticasone_propionate"=>"Fluticasone propionate (Flonase)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_l_allergy_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("2_l_allergy_discontinued{@}=={@}other"), "This field is required if you specified 'other'");


        //q. m
        $this->form->addElement("static", null, "m. Is the participant currently taking any medications for diabetes (select all that apply):");
        $this->form->addElement("select", "2_m_diabetes_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "glucophage"=>"Glucophage", "glyburide"=>"Glyburide (Diabeta)", "insulin"=>"Insulin", "gliclazide"=>"Gliclazide (Diamicron)", "repaglinide"=>"Repaglinide (GlucoNorm)", "acarbose"=>"Acarbose (Prandase)", "sitabliptin"=>"Sitabliptin (Januvia)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '8'");
        $this->addTextAreaElement("2_m_diabetes_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("2_m_diabetes_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_m_diabetes_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "glucophage"=>"Glucophage", "glyburide"=>"Glyburide (Diabeta)", "insulin"=>"Insulin", "gliclazide"=>"Gliclazide (Diamicron)", "repaglinide"=>"Repaglinide (GlucoNorm)", "acarbose"=>"Acarbose (Prandase)", "sitabliptin"=>"Sitabliptin (Januvia)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '8'");
        $this->addTextAreaElement("2_m_diabetes_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("2_m_diabetes_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_m_diabetes_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "glucophage"=>"Glucophage", "glyburide"=>"Glyburide (Diabeta)", "insulin"=>"Insulin", "gliclazide"=>"Gliclazide (Diamicron)", "repaglinide"=>"Repaglinide (GlucoNorm)", "acarbose"=>"Acarbose (Prandase)", "sitabliptin"=>"Sitabliptin (Januvia)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '8'");
        $this->addTextAreaElement("2_m_diabetes_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("2_m_diabetes_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. n
        $this->form->addElement("static", null, "n. Is the participant currently taking any corticosteroids inhalator (select all that apply):");
        $this->form->addElement("select", "2_n_corticosteroids_inhalator_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "fluticasone"=>"Fluticasone (Flovent, Flovent Rotadisk)", "budesonide"=>"Budesonide (Pulmicort, Pulmicort turbuhaler, Symbicort)", "beclomethasone"=>"Beclomethasone (Beclovent, Becloforte, Vanceril)", "triamcinolone"=>"Triamcinolone (Azmacort)", "beclomethasone_dipropionate"=>"Beclomethasone Dipropionate (QVAR)", "mometasone_fuorate"=>"Mometasone Fuorate / Formoterol Fumarate Dihydrate (Zenhale)", "fluticasone_propionate"=>"Fluticasone Propionate  (Advair)", "ciclesonide"=>"Ciclesonide (Omnaris)", "beclomethasone_beconase"=>"Beclomethasone (Beconase)", "fusidic_acid"=>"Fusidic acid (Fucidin) (cream)", "hydrocortisone_acetate"=>"Hydrocortisone acetate (Uremol HC, HemCort, Anusol)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_n_corticosteroids_inhalator_su_other", $this->indent . $this->indent . "Other SU inhalator (specify):", array("2_n_corticosteroids_inhalator_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_n_corticosteroids_inhalator_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "fluticasone"=>"Fluticasone (Flovent, Flovent Rotadisk)", "budesonide"=>"Budesonide (Pulmicort, Pulmicort turbuhaler, Symbicort)", "beclomethasone"=>"Beclomethasone (Beclovent, Becloforte, Vanceril)", "triamcinolone"=>"Triamcinolone (Azmacort)", "beclomethasone_dipropionate"=>"Beclomethasone Dipropionate (QVAR)", "mometasone_fuorate"=>"Mometasone Fuorate / Formoterol Fumarate Dihydrate (Zenhale)", "fluticasone_propionate"=>"Fluticasone Propionate  (Advair)", "ciclesonide"=>"Ciclesonide (Omnaris)", "beclomethasone_beconase"=>"Beclomethasone (Beconase)", "fusidic_acid"=>"Fusidic acid (Fucidin) (cream)", "hydrocortisone_acetate"=>"Hydrocortisone acetate (Uremol HC, HemCort, Anusol)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_n_corticosteroids_inhalator_prn_other", $this->indent . $this->indent . "Other PRN inhalator (specify):", array("2_n_corticosteroids_inhalator_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_n_corticosteroids_inhalator_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "fluticasone"=>"Fluticasone (Flovent, Flovent Rotadisk)", "budesonide"=>"Budesonide (Pulmicort, Pulmicort turbuhaler, Symbicort)", "beclomethasone"=>"Beclomethasone (Beclovent, Becloforte, Vanceril)", "triamcinolone"=>"Triamcinolone (Azmacort)", "beclomethasone_dipropionate"=>"Beclomethasone Dipropionate (QVAR)", "mometasone_fuorate"=>"Mometasone Fuorate / Formoterol Fumarate Dihydrate (Zenhale)", "fluticasone_propionate"=>"Fluticasone Propionate  (Advair)", "ciclesonide"=>"Ciclesonide (Omnaris)", "beclomethasone_beconase"=>"Beclomethasone (Beconase)", "fusidic_acid"=>"Fusidic acid (Fucidin) (cream)", "hydrocortisone_acetate"=>"Hydrocortisone acetate (Uremol HC, HemCort, Anusol)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_n_corticosteroids_inhalator_discontinued_other", $this->indent . $this->indent . "Other discontinued inhalator (specify):", array("2_n_corticosteroids_inhalator_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. o
        $this->form->addElement("static", null, "o. Is the participant currently taking any anxiolytics/Benzodiazepines (select all that apply):");
        $this->form->addElement("select", "2_o_anxiolytics_benzodiazepines_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "lorazepam"=>"Lorazepam (Ativan)", "temazepam"=>"Temazepam (Restoril)", "triazolam"=>"Triazolam (Halcion)", "clonazepam"=>"Clonazepam (Rivotril, Klonopin)", "alprazolam"=>"Alprazolam (Xanax)", "oxazepam"=>"Oxazepam (Serax)", "nitrazepam"=>"Nitrazepam (Mogadon)", "bromazepam"=>"Bromazepam (Lectopam)", "chlordiazepoxide"=>"Chlordiazepoxide (Librium)", "diazepam"=>"Diazepam (Valium)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_o_anxiolytics_benzodiazepines_su_other", $this->indent . $this->indent . "Other SU anxiolytics/Benzodiazepines (specify):", array("2_o_anxiolytics_benzodiazepines_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_o_anxiolytics_benzodiazepines_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "lorazepam"=>"Lorazepam (Ativan)", "temazepam"=>"Temazepam (Restoril)", "triazolam"=>"Triazolam (Halcion)", "clonazepam"=>"Clonazepam (Rivotril, Klonopin)", "alprazolam"=>"Alprazolam (Xanax)", "oxazepam"=>"Oxazepam (Serax)", "nitrazepam"=>"Nitrazepam (Mogadon)", "bromazepa"=>"Bromazepam (Lectopam)", "chlordiazepoxide"=>"Chlordiazepoxide (Librium)", "diazepam"=>"Diazepam (Valium)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_o_anxiolytics_benzodiazepines_prn_other", $this->indent . $this->indent . "Other PRN anxiolytics/Benzodiazepines (specify):", array("2_o_anxiolytics_benzodiazepines_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_o_anxiolytics_benzodiazepines_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "lorazepam"=>"Lorazepam (Ativan)", "temazepam"=>"Temazepam (Restoril)", "triazolam"=>"Triazolam (Halcion)", "clonazepam"=>"Clonazepam (Rivotril, Klonopin)", "alprazolam"=>"Alprazolam (Xanax)", "oxazepam"=>"Oxazepam (Serax)", "nitrazepam"=>"Nitrazepam (Mogadon)", "bromazepa"=>"Bromazepam (Lectopam)", "chlordiazepoxide"=>"Chlordiazepoxide (Librium)", "diazepam"=>"Diazepam (Valium)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_o_anxiolytics_benzodiazepines_discontinued_other", $this->indent . $this->indent . "Other discontinued anxiolytics/Benzodiazepines (specify):", array("2_o_anxiolytics_benzodiazepines_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. p
        $this->form->addElement("static", null, "p. Is the participant currently taking any antidepressants/Selective Serotonin Reuptake Inhibitors (SSRI) (select all that apply):");
        $this->form->addElement("select", "2_p_antidepressants_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "venlafaxine"=>"Venlafaxine (Effexor)", "citalopram"=>"Citalopram (Celexa)", "paroxetine"=>"Paroxetine (Paxil)", "sertaline"=>"Sertaline (Zoloft)", "bupropion"=>"Bupropion (Wellbutrin)", "mirtazipine"=>"Mirtazipine (Remeron)", "fluoxetine"=>"Fluoxetine (Prozac)", "duloxetine"=>"Duloxetine (Cymbalta)", "escitalopram"=>"Escitalopram (Cipralex)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_p_antidepressants_su_other", $this->indent . $this->indent . "Other SU antidepressants (specify):", array("2_p_antidepressants_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_p_antidepressants_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "venlafaxine"=>"Venlafaxine (Effexor)", "citalopram"=>"Citalopram (Celexa)", "paroxetine"=>"Paroxetine (Paxil)", "sertaline"=>"Sertaline (Zoloft)", "bupropion"=>"Bupropion (Wellbutrin)", "mirtazipine"=>"Mirtazipine (Remeron)", "fluoxetine"=>"Fluoxetine (Prozac)", "duloxetine"=>"Duloxetine (Cymbalta)", "escitalopram"=>"Escitalopram (Cipralex)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_p_antidepressants_prn_other", $this->indent . $this->indent . "Other PRN antidepressants (specify):", array("2_p_antidepressants_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_p_antidepressants_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "venlafaxine"=>"Venlafaxine (Effexor)", "citalopram"=>"Citalopram (Celexa)", "paroxetine"=>"Paroxetine (Paxil)", "sertaline"=>"Sertaline (Zoloft)", "bupropion"=>"Bupropion (Wellbutrin)", "mirtazipine"=>"Mirtazipine (Remeron)", "fluoxetine"=>"Fluoxetine (Prozac)", "duloxetine"=>"Duloxetine (Cymbalta)", "escitalopram"=>"Escitalopram (Cipralex)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_p_antidepressants_discontinued_other", $this->indent . $this->indent . "Other discontinued antidepressants (specify):", array("2_p_antidepressants_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. q
        $this->form->addElement("static", null, "q. Is the participant currently taking any Alpha 1A receptor antagonists/5¿-reductase inhibitors/benign prostatic hyperplasia (select all that apply):");
        $this->form->addElement("select", "2_q_alpha_a1_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "tamsulosine"=>"Tamsulosine (Flomax)", "finasteride"=>"Finasteride (Proscar)", "dutasteride"=>"Dutasteride (Avodart)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_q_alpha_a1_su_other", $this->indent . $this->indent . "Other SU Alpha 1A receptor antagonists (specify):", array("2_q_alpha_a1_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_q_alpha_a1_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "tamsulosine"=>"Tamsulosine (Flomax)", "finasteride"=>"Finasteride (Proscar)", "dutasteride"=>"Dutasteride (Avodart)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_q_alpha_a1_prn_other", $this->indent . $this->indent . "Other PRN Alpha 1A receptor antagonists (specify):", array("2_q_alpha_a1_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_q_alpha_a1_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "tamsulosine"=>"Tamsulosine (Flomax)", "finasteride"=>"Finasteride (Proscar)", "dutasteride"=>"Dutasteride (Avodart)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_q_alpha_a1_discontinued_other", $this->indent . $this->indent . "Other discontinued Alpha 1A receptor antagonists (specify):", array("2_q_alpha_a1_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. r
        $this->addTextAreaElement("2_r_su_other", "r. Is the participant is taking any other SU medications/supplements (specify):", array("2_r_su_other{@}=={@}NEVER_REQUIRED"));
        $this->addTextAreaElement("2_r_prn_other", $this->indent . "Is the participant is taking any other PRN medications/supplements (specify):", array("2_r_prn_other{@}=={@}NEVER_REQUIRED"));
        $this->addTextAreaElement("2_r_discontinued_other", $this->indent . "Has the participant discontinued any other medications/supplements (specify):", array("2_r_discontinued_other{@}=={@}NEVER_REQUIRED"));

/*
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
*/
    }


    function _page3(){

        $this->form->addElement("header", null, "Follow-up Visit (" .substr($this->timepoint, 1, 1). "mo) 3");
        $this->form->addElement("static", null, "</br>");


	$this->form->addElement("static", null, "3. Medical questionnaire"); 
	$this->form->addElement("static", null, $this->indent . "Since last visit, has the participant:"); 

	$db =& Database::singleton();
//differentiating PRE vs NAP form
	$visit_label = $db->pselectOne("SELECT Visit_label from session where ID =:sid", array("sid"=>$this->sessionID));
	if ($visit_label != 'PREFU12' && $visit_label != 'PREFU24') {

		$this->form->addElement("select", "3_medical_questionnaire_a", $this->indent . "a. Had any signs or symptoms suggestive of an ulcer", $this->yesNo); 
		$this->form->addElement("select", "3_medical_questionnaire_b", $this->indent . "b. Been diagnosed with an uncomplicated ulcer", $this->yesNo); 
		$this->form->addElement("select", "3_medical_questionnaire_c", $this->indent . "c. Had a peptic ulcer complicated by peforation, hemorrhage or obstruction", $this->yesNo); 
		$this->form->addElement("static", "3_medical_questionnaire_d", $this->indent . "d. If the participant is currently experiencing any of the following symptoms or has experienced them since last visit, please select yes");
		$this->form->addElement("static", null, "</br>");

	}

		$symptoms = array("drug_allergy"=>"Drug allergic reaction/hypersensitivity", "sinusitis"=>"Sinusitis", "smell_loss"=>"Loss of sense of smell", "pruritis"=>"Pruritis", "urticaria"=>"Urticaria", "pigmentation_changes"=>"Pigmentation changes", "erythema_rash"=>"Erythema multiforme/rash/redness", "bruising"=>"Bruising", "petechiae_purpura"=>"Petechiae/purpura", "epistaxis"=>"Epistaxis", "hemoptysis"=>"Hemoptysis", "hematemesis"=>"Hematemesis", "melena"=>"Melena", "rectal_bleeding"=>"Rectal bleeding", "hematochezia"=>"Hematochezia", "vaginal_bleeding"=>"Vaginal bleeding", "hematuria"=>"Hematuria", "anemia"=>"Anemia", "hemorrhage"=>"Hemorrhage", "urinary_reduction"=>"Sustained reduction in urinary output", "incontinence"=>"Incontinence", "shortness_of_breath"=>"Shortness of breath", "peripheral_oedema"=>"Peripheral oedema", "unexplained_weight_gain"=>"Unexplained weight gain", "unexplained_weight_loss"=>"Unexplained weight loss", "dysphagia"=>"Dysphagia", "dyspepsia"=>"Dyspepsia", "nausea"=>"Nausea", "acid_reflux"=>"Acid reflux", "other_abdominal_pain"=>"Other abdominal pain", "stomatitis_pharyngitis"=>"Stomatitis/pharyngitis", "vomiting"=>"Vomiting", "diarrhea"=>"Diarrhea", "costovertebral_tenderness_back"=>"Costovertebral angle tenderness in back", "lower_back_pain"=>"Lower back pain", "tinnitus"=>"Tinnitus", "dizziness_vertigo"=>"Dizziness/vertigo", "insomnia"=>"Insomnia", "headache"=>"Headache", "numbness_tingling"=>"Numbness/tingling", "tremor_shakiness"=>"Tremor/shakiness", "falls"=>"Falls", "fainting_syncopy"=>"Fainting/syncopy", "uncontrolled_high_blood_pressure"=>"Uncontrolled high blood pressure", "uncontrolled_hyperglycemia"=>"Uncontrolled hyperglycemia", "other_symptom1"=>"Other symptom #1:", "other_symptom2"=>"Other symptom #2:", "other_symptom3"=>"Other symptom #3:", "other_symptom4"=>"Other symptom #4:", "other_symptom5"=>"Other symptom #5:"); 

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

        $age = array_combine(range(30, 110), range(30, 110));
        $age = array(null=>'', 'not_applicable'=>'N/A') + $age + array("not_answered"=>"Not Answered");

        if ($this->timepoint == '24') {
                $this->form->addElement("static", null, "5. Updates on family history:");
                $this->form->addElement("select", "family_update", "Updates on Family History of first degree relative(s) with Alzheimer-like dementia since Eligibility visit?", $this->yesNo);
                $this->form->addElement("static", null, "<b>(only complete related questions below if there has been a change since eligibility visit)</b>");

                $group[] =&$this->form->createElement("static", "age_onset_header", null);
                $group[] =&$this->form->createElement("static", "age_death_header", null);
                $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
                unset($group);

                $group[] = &$this->form->createElement("select", "family_mother_onset_update", "", $age);
                $group[] = &$this->form->createElement("select", "family_mother_death_update", "", $age);
                $this->form->addGroup($group, "family_mother_onset_update", $this->indent . "Mother", $this->_GUIDelimiter, false);
                unset($group);
                $this->XINRegisterRule("family_mother_onset_update", array("family_mother_onset_update{@}=={@}NEVER_REQUIRED"), "family_mother_onset_update");
                $this->XINRegisterRule("family_mother_death_update", array("family_mother_death_update{@}=={@}NEVER_REQUIRED"), "family_mother_death_update");


                $group[] = &$this->form->createElement("select", "family_father_onset_update", "", $age);
                $group[] = &$this->form->createElement("select", "family_father_death_update", "", $age);
                $this->form->addGroup($group, "family_father_onset_update", $this->indent . "Father", $this->_GUIDelimiter, false);
                unset($group);
                $this->XINRegisterRule("family_father_onset_update", array("family_father_onset_update{@}=={@}NEVER_REQUIRED"), "family_father_onset_update");
                $this->XINRegisterRule("family_father_death_update", array("family_father_death_update{@}=={@}NEVER_REQUIRED"), "family_father_death_update");

                for ($i = 1; $i <= 6; $i++) { 
                    $group[] = &$this->form->createElement("select", "family_sibling_{$i}_onset_update", "", $age);
                    $group[] = &$this->form->createElement("select", "family_sibling_{$i}_death_update", "", $age);
                    $this->form->addGroup($group, "family_sibling_{$i}_onset_update", $this->indent . "Sibling", $this->_GUIDelimiter, false);
                    unset($group);
                    $this->XINRegisterRule("family_sibling_{$i}_onset_update", array("family_sibling_{$i}_onset_update{@}=={@}NEVER_REQUIRED"), "family_sibling_{$i}_onset_update");
                    $this->XINRegisterRule("family_sibling_{$i}_death_update", array("family_sibling_{$i}_death_update{@}=={@}NEVER_REQUIRED"), "family_sibling_{$i}_death_update");
                }

                $this->form->addElement("static", null, "</br>");

                $this->form->addElement("select", "family_memory", "Have any other family members developed memory problems since Eligibility visit?", $this->yesNo);
                $this->addTextAreaElement("family_memory_specify", $this->indent . "If yes, specify:", array("family_memory{@}=={@}yes"), "Required if developed memory problems");

                $this->form->addElement("static", null, "</br>");

                $this->form->addElement("select", "family_enrollment", "Do you have a family member who was enrolled in the PREVENT-AD STUDY since your eligibility visit?", $this->yesNo);

                $this->form->addElement("static", null, "</br>");

                $this->form->addElement("static", null, "</br>");

                $this->form->addElement("static", null, "<b>Life Style Update</b>");
                $this->form->addElement("select", "habits_update", "You have told us about your appetite/sleeping habits and about your tobacco/drug consumption at your EL visit. Is here any change in those habits since your EL visit?", $this->yesNo);
                $this->form->addElement("static", null, "<b>IF NO: Go to question 14. IF YES: specify the changes below:</b>");
                $normalAbnormal = array(NULL=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered");
                $substanceConsumption = array(NULL=>"", "never"=>"Never", "stopped"=>"Stopped", "yes"=>"Yes", "not_answered"=>"Not Answered");
                $this->form->addElement("select", "appetite_habits_update", "6. Appetite habits:", $normalAbnormal);
                $this->addTextAreaElement("abnormal_appetite_update", $this->indent . "If abnormal, please specify:", array("appetite_habits_update{@}=={@}abnormal"), "Required if you specified 'abnormal'");
                $this->form->addElement("select", "sleeping_habits_update", "7. Sleeping habits:", $normalAbnormal);
                $this->addTextAreaElement("abnormal_sleeping_update", $this->indent . "If abnormal, please specify:", array("sleeping_habits_update{@}=={@}abnormal"), "Required if you specified 'abnormal'");

                $this->form->addElement("select", "cigarette_smoking_update", "8. Cigarette smoking:", $substanceConsumption);
                $this->addTextAreaElement("cigarette_stopped_update", $this->indent . "If stopped, when?", array("cigarette_smoking_update{@}=={@}stopped"), "Required if selected 'stopped'");
                $this->addTextAreaElement("cigarette_yes_update", $this->indent . "If yes, please specify quantity:", array("cigarette_smoking_update{@}=={@}yes"), "Required if selected 'yes'");
                $this->form->addElement("select", "cigar_smoking_update", "9. Cigar smoking:", $substanceConsumption);
                $this->addTextAreaElement("cigar_stopped_update", $this->indent . "If stopped, when?", array("cigar_smoking_update{@}=={@}stopped"), "Required if selected 'stopped'");
                $this->addTextAreaElement("cigar_yes_update", $this->indent . "If yes, please specify quantity:", array("cigar_smoking_update{@}=={@}yes"), "Required if selected 'yes'");
                $this->form->addElement("select", "pipe_smoking_update", "10. Pipe smoking:", $substanceConsumption);
                $this->addTextAreaElement("pipe_stopped_update", $this->indent . "If stopped, when?", array("pipe_smoking_update{@}=={@}stopped"), "Required if selected 'stopped'");
                $this->addTextAreaElement("pipe_yes_update", $this->indent . "If yes, please specify quantity:", array("pipe_smoking_update{@}=={@}yes"), "Required if selected 'yes'");
                $this->form->addElement("select", "drug_consumption_update", "11. Drug consumption", $substanceConsumption);
                $this->addTextAreaElement("drug_stopped_update", $this->indent . "If stopped, when?", array("drug_consumption_update{@}=={@}stopped"), "Required if selected 'stopped'");
                $this->addTextAreaElement("drug_yes_update", $this->indent . "If yes, please specify quantity:", array("drug_consumption_update{@}=={@}yes"), "Required if selected 'yes'");
                $this->form->addElement("select", "alcohol_consumption_update", "12. Alcohol consumption", $substanceConsumption);
                $this->addTextAreaElement("alcohol_stopped_update", $this->indent . "If stopped, when?", array("alcohol_consumption_update{@}=={@}stopped"), "Required if selected 'stopped'");
                $this->addTextAreaElement("alcohol_yes_update", $this->indent . "If yes, please specify quantity:", array("alcohol_consumption_update{@}=={@}yes"), "Required if selected 'yes'");
                $this->form->addElement("select", "dependency_update", "13. In the opinion of study physician is there any abuse or dependence?", $this->yesNo);
                $this->form->addElement("static", null, "If yes, No longer eligible");

                $this->XINRegisterRule("appetite_habits_update", array("appetite_habits_update{@}=={@}NEVER_REQUIRED"), "appetite_habits_update");
                $this->XINRegisterRule("sleeping_habits_update", array("sleeping_habits_update{@}=={@}NEVER_REQUIRED"), "sleeping_habits_update");
                $this->XINRegisterRule("cigarette_smoking_update", array("cigarette_smoking_update{@}=={@}NEVER_REQUIRED"), "cigarette_smoking_update");
                $this->XINRegisterRule("cigar_smoking_update", array("cigar_smoking_update{@}=={@}NEVER_REQUIRED"), "cigar_smoking_update");
                $this->XINRegisterRule("pipe_smoking_update", array("pipe_smoking_update{@}=={@}NEVER_REQUIRED"), "pipe_smoking_update");
                $this->XINRegisterRule("drug_consumption_update", array("drug_consumption_update{@}=={@}NEVER_REQUIRED"), "drug_consumption_update");
                $this->XINRegisterRule("alcohol_consumption_update", array("alcohol_consumption_update{@}=={@}NEVER_REQUIRED"), "alcohol_consumption_update");
                $this->XINRegisterRule("dependency_update", array("dependency_update{@}=={@}NEVER_REQUIRED"), "dependency_update");

                $this->form->addElement("static", null, "</br>");

                $this->form->addElement("static", null, "<b>Physical Activity Level</b>");
                $this->addTextAreaElement("physical_activity_description_update", "14. Description of physical activities: (type and hours per week)");
                $activityLevels = array(NULL=>"", "light_intensity"=>"Light intensity", "reg_light_intensity"=>"Regular Light intensity", "reg_mod_intensity"=>"Regular Moderate intensity", "reg_high_intensity"=>"Regular High intensity", "not_answered"=>"Not Answered");
                $this->form->addElement("select", "activity_level_update", $this->indent . "Physical activity level:", $activityLevels);

                $this->form->addElement("static", null, "</br>");

        }

        if ($this->timepoint != '03') {
            $this->form->addElement("select", "physical", "15. Was a physical examination completed at this visit?", $this->yesNo); 
            $this->form->addElement("static", null, $this->indent . "If yes, summary of physical exam:");
            $this->form->addElement("static", null, "</br>");
            $this->form->addElement("static", null, "<b>Physical Examination</b>");
            $physical = array("general_appearance"=>"General appearance (hygiene, mobility, cooperation, speech quality, mood)", "skin"=>"Skin (rashed, lesion, colour, scars)", "eyes"=>"Eyes (vision test result, visual aids)", "ears"=>"Ears (hearing aids, otoscopic exam)", "mouth"=>"Mouth (dentures, tongue, gum hygiene)", "head_neck"=>"Head and neck (inspection, lymph nodes, thyroid)", "heart"=>"Heart (rate, rhythm, murmur, pulses)", "lung"=>"Lung (auscultation, rales, wheezes, rhonchies)", "abdomen"=>"Abdomen (inspection, bowel sounds, tenderness, liver, mass)", "musculoskeletal"=>"Musculoskeletal (edema, deformities, colour, varicosities, strength, mass)");

            foreach ($physical as $field=>$value)
            {

                $this->form->addElement("select", "$field", $this->indent . "$value:", array(null=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered"));
                $this->XINRegisterRule("{$field}", array("physical{@}=={@}yes"), "Required if physical was done");
                $this->addTextAreaElement("{$field}_abnormal", $this->indent . $this->indent . "If abnormal, specify:", array("$field{@}=={@}abnormal"), "Required if specified 'abnormal'");
            }

            $this->form->addElement("select", "rectal_exam", "16. Was a rectal examination done at this visit?", $this->yesNo);
            $this->form->addElement("select", "genital_exam", "17. Was a genital examination done at this visit?", $this->yesNo);
            $this->form->addElement("select", "neurological_exam", "18. Was a neurological examination done at this visit?", $this->yesNo);
            $this->form->addElement("static", null, $this->indent . "If yes, enter results below:");
            $this->form->addElement("static", null, "</br>");
            $this->form->addElement("static", null, "<b>Neurological Examination</b>");
            $this->form->addElement("static", null, "</br>");

            $normAbnorm = array(null=>"", "1_normal"=>"1 Normal", "2_abnormal"=>"2 Abnormal", "not_answered"=>"Not Answered");

            $this->form->addElement("static", null, "<b>1. Cranial nerves</b>");
            $cranial_nerves = array("II"=>"II", "perral"=>"Perral", "visual_fields"=>"Visual fields", "III_IV_VI"=>"III IV VI", "EOM"=>"EOMs", "nystagmus"=>"Nystagmus", "V"=>"V", "VII"=>"VII", "VIII"=>"VIII", "IX_X"=>"IX X", "XI"=>"XI", "XII"=>"XII");

            foreach ($cranial_nerves as $field=>$value) {
                $this->form->addElement("select", "cranial_$field", $this->indent . "$value:", $normAbnorm);
                $this->XINRegisterRule("cranial_{$field}", array("neurological_exam{@}=={@}yes"), "Required if neurological exam was done");
                $this->addTextAreaElement("cranial_{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("cranial_$field{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
            }

            $this->form->addElement("static", null, "<b>2. Motor</b>");
            $motor = array("motor_arms_proximal"=>"Arms - proximal:", "motor_arms_distal"=>"Arms - distal:", "motor_legs_proximal"=>"Legs - proximal:", "motor_legs_distal"=>"Legs - distal:", "motor_tone"=>"Tone:", "motor_bulk"=>"Bulk:");

            foreach ($motor as $field => $value) {
                $this->form->addElement("select", "$field", $this->indent . "$value", $normAbnorm);
                $this->XINRegisterRule("{$field}", array("neurological_exam{@}=={@}yes"), "Required if neurological exam was done");
                $this->addTextAreaElement("{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("$field{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
            }

            $this->form->addElement("static", null, "<b>3. Sensory</b>");
            $sensory = array("pinprick"=>"Pinprick", "fine_touch"=>"Fine touch", "position"=>"Position", "vibration"=>"Vibration");

            foreach ($sensory as $field=>$value) {
                $this->form->addElement("select", "sensory_$field", $this->indent . "$value:", $normAbnorm);
                $this->XINRegisterRule("sensory_{$field}", array("neurological_exam{@}=={@}yes"), "Required if neurological exam was done");
                $this->addTextAreaElement("sensory_{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("sensory_$field{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
            }

            $this->form->addElement("static", null, "<b>4. Cerebellar</b>");
            $this->form->addElement("select", "cerebellar_finger_nose", $this->indent . "Finger to nose:", $normAbnorm);
            $this->XINRegisterRule("cerebellar_finger_nose", array("neurological_exam{@}=={@}yes"), "Required if neurological exam was done");
            $this->addTextAreaElement("cerebellar_finger_nose_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("cerebellar_finger_nose{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
            $this->form->addElement("select", "cerebellar_heel_shin", $this->indent . "Heel to shin:", $normAbnorm);
            $this->XINRegisterRule("cerebellar_heel_shin", array("neurological_exam{@}=={@}yes"), "Required if neurological exam was done");
            $this->addTextAreaElement("cerebellar_heel_shin_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("cerebellar_heel_shin{@}=={@}2_abnormal"), "Required if specified 'abnormal'");

            $this->form->addElement("static", null, "<b>5. Frontal Lobe</b>");
            $frontal_lobe = array("suck"=>"Suck", "snout"=>"Snout", "grasp"=>"Grasp", "palmo_mental"=>"Palmo mental", "glabellar"=>"Glabellar");

            foreach ($frontal_lobe as $field=>$value) {
                $this->form->addElement("select", "frontal_lobe_$field", $this->indent . "$value:", $normAbnorm);
                $this->XINRegisterRule("frontal_lobe_{$field}", array("neurological_exam{@}=={@}yes"), "Required if neurological exam was done");
                $this->addTextAreaElement("frontal_lobe_{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("frontal_lobe_$field{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
            }


            $this->form->addElement("static", null, "<b>6. Gait</b>");
            $this->form->addElement("select", "gait_standard", $this->indent . "Standard:", $normAbnorm);
            $this->XINRegisterRule("gait_standard", array("neurological_exam{@}=={@}yes"), "Required if neurological exam was done");
            $this->addTextAreaElement("gait_standard_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("gait_standard{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
            $this->form->addElement("select", "gait_tandem", $this->indent . "Tandem:", $normAbnorm);
            $this->XINRegisterRule("gait_tandem", array("neurological_exam{@}=={@}yes"), "Required if neurological exam was done");
            $this->addTextAreaElement("gait_tandem_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("gait_tandem{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
            $this->form->addElement("select", "gait_rhomberg", $this->indent . "Rhomberg:", $normAbnorm);
            $this->XINRegisterRule("gait_rhomberg", array("neurological_exam{@}=={@}yes"), "Required if neurological exam was done");
            $this->addTextAreaElement("gait_rhomberg_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("gait_rhomberg{@}=={@}2_abnormal"), "Required if specified 'abnormal'");
            $this->form->addElement("static", null, "</br>");

            $normAbnorm = array(null=>"", "0_absent"=>"0 Absent", "1_decrease"=>"1 Decrease", "2_normal"=>"2 Normal", "3_increase"=>"3 Increase", "4_hyperactive"=>"4 Hyperactive", "not_answered"=>"Not Answered");

            $this->form->addElement("static", null, "<b>7.</b>");
            $bodyPart = array("biceps_right"=>"Biceps - right", "biceps_left"=>"Biceps - left", "triceps_right"=>"Triceps - right", "triiceps_left"=>"Triceps - left", "brachioradialis_right"=>"Brachioradialis - right", "brachioradialis_left"=>"Brachioradialis - left", "knee_right"=>"Knee - right", "knee_left"=>"Knee - left", "ankle_right"=>"Ankle - right", "ankle_left"=>"Ankle - left", "plantar_response_right"=>"Plantar response- right", "plantar_response_left"=>"Plantar response - left");

            foreach($bodyPart as $field=>$value) {
                $this->form->addElement("select", "$field", $this->indent . "$value:", $normAbnorm);
                $this->XINRegisterRule("{$field}", array("neurological_exam{@}=={@}yes"), "Required if neurological exam was done");
                $this->addTextAreaElement("{$field}_abnormalities", $this->indent . $this->indent . "If abnormal, specify:", array("{$field}_abnormalities{@}=={@}NEVER_REQUIRED"));
            }

            $this->form->addElement("static", null, "</br>");
  
            $neurological = array("cranial_nerve"=>"Cranial nerve functions", "tendon_reflexes"=>"Deep tendon reflexes (including Babinski)", "motor_exam"=>"Motor examination, including muscle tone, tremor or cog-wheeling", "gait_station"=>"Gait and station (including Rombe procedure)", "primitive_reflexes"=>"Primitive reflexes (snout, visual or tactile suck, grasp, glabellar Palmomental)", "sensorium"=>"Sensorium", "range_affect"=>"Range or affect", "expressive_speech"=>"Expressive speech");

            $this->form->addElement("static", null, "4e. Summary of neurological findings:");
            $this->form->addElement("static", null, "</br>");

            foreach ($neurological as $field=>$value)
            {
                $this->form->addElement("select", "$field", $this->indent . "$value:", array(null=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered"));
                $this->XINRegisterRule("{$field}", array("neurological_exam{@}=={@}yes"), "Required if neurological exam was done");
                $this->addTextAreaElement("{$field}_abnormal", $this->indent . $this->indent . "If abnormal, specify:", array("$field{@}=={@}abnormal"), "Required if specified 'abnormal'");
            }
            $this->form->addElement("static", null, "</br>");
        }

//differentiating PRE vs NAP form
//5_continue_trial placed at the end for PREFU12 forms
	$visit_label = $db->pselectOne("SELECT Visit_label from session where ID =:sid", array("sid"=>$this->sessionID));
	if ($visit_label == 'PREFU12' || $visit_label == 'PREFU24') {

		$this->form->addElement("select", "6_blood_labs", "5. Was blood collected for routine labs at this visit?", $this->yesNo);
		$this->addTextAreaElement("6_blood_labs_reason", $this->indent . "If no, reason:", array("6_blood_labs{@}=={@}no"), "Please specify a reason");
		$this->form->addElement("select", "6_blood_biosamples", "Was blood collected for biosamples at this visit?", $this->yesNo);
		$this->addTextAreaElement("6_blood_biosamples_reason", $this->indent . "If no, reason:", array("6_blood_biosamples{@}=={@}no"), "Please Specify a reason");
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "7_urinalysis_chemstrip", "6. Was urinalysis by Chemstrip done at this visit?", $this->yesNo);
		$this->addTextAreaElement("7_urinalysis_chemstrip_reason", $this->indent . "If no, reason:", array("7_urinalysis_chemstrip{@}=={@}no"), "Please specify a reason");
		$this->form->addElement("select", "7_urine_biosamples", "Was urine collected for biosamples at this visit?", $this->yesNo);
		$this->addTextAreaElement("7_urine_biosamples_reason", $this->indent . "If no, reason:", array("7_urine_biosamples{@}=={@}no"), "Please specify a reason");
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "7_glucose", $this->indent . "Glucose:", array(null=>"", "normal"=>"Normal", "50"=>"50mg/dl", "100"=>"100mg/dl", "300"=>"300mg/dl", "1000"=>"1000mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "7_protein", $this->indent . "Protein:", array(null=>"", "negative"=>"Negative", "30"=>"+30mg/dl", "100"=>"+100mg/dl", "500"=>"+500mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));
		$this->XINRegisterRule("7_glucose", array("7_urine_biosamples{@}=={@}yes"), "Required if urinalysis done");
		$this->XINRegisterRule("7_protein", array("7_urine_biosamples{@}=={@}yes"), "Required if urinalysis done");
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "8_EKG", "7. Was resting EKG done at this visit?", $this->yesNo);
		$this->addTextAreaElement("8_EKG_no_reason", $this->indent . "If no, reason:", array("8_EKG{@}=={@}no"), "Please specify a reason"); 
		$this->form->addElement("select", "8_EKG_result", $this->indent . "If yes, is resting EKG:", array(null=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered")); 
		$this->XINRegisterRule("8_EKG_result", array("8_EKG{@}=={@}yes"), "Required if EKG done");
		$this->addTextAreaElement("8_EKG_abnormal", $this->indent . "If abnormal, interpretation:", array("8_EKG_result{@}=={@}abnormal"), "Required if abnormal result"); 
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("static", null, "8. Blood pressure:");
		$this->addTextElement("9_systolic_bp", $this->indent . "Systolic:");
		$this->addTextElement("9_diastolic_bp", $this->indent . "Diastolic:");
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "10_bp_range", "9. Are the BP values recorded considered to be in the normal range?", $this->yesNo);
		$this->form->addElement("static", null, $this->indent . "<i>If no, record as an AE</i>");
		$this->form->addElement("static", null, "</br>");

		$this->addTextElement("11_pulse", "10. Pulse (/min):");
		$this->form->addElement("select", "11_pulse_regularity", $this->indent . "Is pulse regular or irregular?", array(null=>"", "regular"=>"Regular", "irregular"=>"Irregular", "not_answered"=>"Not Answered"));
		$this->form->addElement("static", null, "</br>");

		$this->addTextElement("12_weight", "11. Weight:");
		$this->form->addElement("select", "12_weight_units", $this->indent . "Kg", array(null=>"", "kg"=>"kg", "not_answered"=>"Not Answered"));
		$this->form->addElement("static", null, "</br>");


		$this->form->addElement("select", "5_continue_cohort", "12. At this point, does the participant have any condition(s) that makes it medically inappropriate to continue the cohort trial?", $this->yesNo);
		$this->form->addElement("static", null, $this->indent . "<i>If yes, stop drug and fill out Study Treatment Interruption form</i>");
		$this->form->addElement("static", null, "</br>");

		$this->addTextAreaElement("comments", "Comments:");
		$this->XINRegisterRule("comments", array("comments{@}=={@}NEVER_REQUIRED"));
		$this->form->addElement("static", null, "</br>");

	} else {
                if ($visit_label == 'NAPFU24') {
        		$this->form->addElement("select", "5_continue_cohort", "5. At this point, does the participant have any condition(s) that makes it medically inappropriate to continue the PREVENT-AD program?", $this->yesNo);
                } else {
        		$this->form->addElement("select", "5_continue_trial", "5. At this point, does the participant have any condition(s) that makes it medically inappropriate to continue the Naproxen trial?", $this->yesNo);
        		$this->form->addElement("static", null, $this->indent . "<i>If yes, stop drug and fill out Study Treatment Interruption form</i>");
                }
        		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "6_blood_labs", "6. Was blood collected for routine labs at this visit?", $this->yesNo);
		$this->addTextAreaElement("6_blood_labs_reason", $this->indent . "If no, reason:", array("6_blood_labs{@}=={@}no"), "Please specify a reason");
		$this->form->addElement("select", "6_blood_biosamples", "Was blood collected for biosamples at this visit?", $this->yesNo);
		$this->addTextAreaElement("6_blood_biosamples_reason", $this->indent . "If no, reason:", array("6_blood_biosamples{@}=={@}no"), "Please Specify a reason");
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "7_urinalysis_chemstrip", "7. Was urinalysis by Chemstrip done at this visit?", $this->yesNo);
		$this->addTextAreaElement("7_urinalysis_chemstrip_reason", $this->indent . "If no, reason:", array("7_urinalysis_chemstrip{@}=={@}no"), "Please specify a reason");
		$this->form->addElement("select", "7_urine_biosamples", "Was urine collected for biosamples at this visit?", $this->yesNo);
		$this->addTextAreaElement("7_urine_biosamples_reason", $this->indent . "If no, reason:", array("7_urine_biosamples{@}=={@}no"), "Please specify a reason");
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "7_glucose", $this->indent . "Glucose:", array(null=>"", "normal"=>"Normal", "50"=>"50mg/dl", "100"=>"100mg/dl", "300"=>"300mg/dl", "1000"=>"1000mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "7_protein", $this->indent . "Protein:", array(null=>"", "negative"=>"Negative", "30"=>"+30mg/dl", "100"=>"+100mg/dl", "500"=>"+500mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));
		$this->XINRegisterRule("7_glucose", array("7_urine_biosamples{@}=={@}yes"), "Required if urinalysis done");
		$this->XINRegisterRule("7_protein", array("7_urine_biosamples{@}=={@}yes"), "Required if urinalysis done");
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "8_EKG", "8. Was resting EKG done at this visit?", $this->yesNo);
		$this->addTextAreaElement("8_EKG_no_reason", $this->indent . "If no, reason:", array("8_EKG{@}=={@}no"), "Please specify a reason"); 
		$this->form->addElement("select", "8_EKG_result", $this->indent . "If yes, is resting EKG:", array(null=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered")); 
		$this->XINRegisterRule("8_EKG_result", array("8_EKG{@}=={@}yes"), "Required if EKG done");
		$this->addTextAreaElement("8_EKG_abnormal", $this->indent . "If abnormal, interpretation:", array("8_EKG_result{@}=={@}abnormal"), "Required if abnormal result"); 
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("static", null, "9. Blood pressure:");
		$this->addTextElement("9_systolic_bp", $this->indent . "Systolic:");
		$this->addTextElement("9_diastolic_bp", $this->indent . "Diastolic:");
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "10_bp_range", "10. Are the BP values recorded considered to be in the normal range?", $this->yesNo);
		$this->form->addElement("static", null, $this->indent . "<i>If no, record as an AE</i>");
		$this->form->addElement("static", null, "</br>");

		$this->addTextElement("11_pulse", "11. Pulse (/min):");
		$this->form->addElement("select", "11_pulse_regularity", $this->indent . "Is pulse regular or irregular?", array(null=>"", "regular"=>"Regular", "irregular"=>"Irregular", "not_answered"=>"Not Answered"));
		$this->form->addElement("static", null, "</br>");

		$this->addTextElement("12_weight", "12. Weight:");
		$this->form->addElement("select", "12_weight_units", $this->indent . "Kg", array(null=>"", "kg"=>"kg", "not_answered"=>"Not Answered"));
		$this->form->addElement("static", null, "</br>");

                $this->form->addElement("static", null, "</br>");
                $this->addDateElement("drug_issued",  "Date drug issued:", $this->dateOptions);
                $this->addTextElement("pills_issued", "Number of pills issued:");
                $this->addDateElement("drug_returned", "Date drug returned:", $this->dateOptions);
                $this->addTextElement("pills_returned", "Number of pills returned:");
                $this->form->addElement("static", null, "</br>");

		$this->addTextAreaElement("comments", "Comments:");
		$this->XINRegisterRule("comments", array("comments{@}=={@}NEVER_REQUIRED"));
		$this->form->addElement("static", null, "</br>");

                $this->form->addElement('static', "compliance_evaluation", "Compliance evaluation (%):");
		$this->form->addElement("static", null, "</br>");
                $this->form->addElement('static', "behavioral_compliance_evaluation", "Behavioral Compliance evaluation (%):");
                $this->form->addElement("static", null, "</br>");

	}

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

    function score()
    {
echo '1';
        if($this->_determineDataEntryCompletionStatus() == "Incomplete")
                return;
echo '2';
        //null scores
        $this->_nullScores($this->scoreLabels);
echo '3';
        //get the saved scores
        $db =& Database::singleton();
        if(PEAR::isError($db)) {
                        return PEAR::raiseError ("Could not connect to database".$db->getMessage());
        }
echo '4';
        //don't calculate compliance if cohort
        $this->sessionID = $db->pselectOne("SELECT sessionid FROM flag where commentid=:cid", array("cid"=>$this->commentID));
        $visit_label = $db->pselectOne("SELECT Visit_label from session where ID =:sid", array("sid"=>$this->sessionID));
        if (strpos($visit_label,'PRE') !== false) {
echo '5';
            return;
        }
echo '6';
        //don't calculate compliance if don't know pills returned or pills issued
        $pills_issued_status = $db->pselectOne("select pills_issued_status from $this->table where CommentId=:cid", array('cid'=>$this->commentID));
        $pills_returned_status = $db->pselectOne("select pills_returned_status from $this->table where CommentId=:cid", array('cid'=>$this->commentID));
        if ($pills_returned_status === "not_answered" || $pills_issued_status === "not_answered") {
echo '7';
            return;
        }
echo '8';
        $drug_issued_date = $db->pselectOne("select drug_issued_date from $this->table where CommentId=:cid", array('cid'=>$this->commentID));
        $drug_returned_date = $db->pselectOne("select drug_returned_date from $this->table where CommentId=:cid", array('cid'=>$this->commentID));
        $datetime1 = new DateTime($drug_issued_date);
        $datetime2 = new DateTime($drug_returned_date);
        $interval = $datetime1->diff($datetime2,true);
        $expected = $interval->days * 2;
        $pills_issued = $db->pselectOne("select pills_issued from $this->table where CommentId=:cid", array('cid'=>$this->commentID));
        $pills_returned = $db->pselectOne("select pills_returned from $this->table where CommentId=:cid", array('cid'=>$this->commentID));
        $taken = $pills_issued - $pills_returned;
        $scores['compliance_evaluation'] = ($taken / $expected) * 100;
echo '9';
        $interruption_from_date = array();
        $interruption_to_date = array();
        $candid = $db->pselectOne("SELECT CandID from session where id=:sid",array('sid'=>$this->sessionID));
        $sessions = $db->pselect("SELECT id from session where candid=:candidate",array('candidate'=>$candid));
        foreach ($sessions as $key => $value) {
                if ($treatment_interruption_commentID = $db->pselectOne("SELECT CommentID from flag where test_name='treatment_interruption' and sessionID={$value['id']}",array()))
                        break;
        }

        //if no interruptions, compliance = behavioral compliance
        if (empty($treatment_interruption_commentID)) {
                $scores['behavioral_compliance_evaluation'] = $scores['compliance_evaluation'];
        } else {
echo '10';
                for ($i = 1; $i <= 30; $i++) {
                        $interruption_from_date[] = $db->pselectOne("SELECT {$i}_interruption_from_date from treatment_interruption where CommentID =:cid",array("cid"=>$treatment_interruption_commentID));
                        $interruption_to_date[] = $db->pselectOne("SELECT {$i}_interruption_to_date from treatment_interruption where CommentID =:cid",array("cid"=>$treatment_interruption_commentID));
                        $interruption_from_date_status[] = $db->pselectOne("SELECT {$i}_interruption_to_date_status from treatment_interruption where CommentID =:cid",array("cid"=>$treatment_interruption_commentID));
                        $interruption_to_date_status[] = $db->pselectOne("SELECT {$i}_interruption_to_date_status from treatment_interruption where CommentID =:cid",array("cid"=>$treatment_interruption_commentID));
                        $treatment_termination[] = $db->pselectOne("SELECT {$i}_treatment_termination from treatment_interruption where CommentID =:cid",array("cid"=>$treatment_interruption_commentID));
                }
                //$visit_date = $db->pselectOne("SELECT Date_taken from $this->table where CommentID =:cid",array("cid"=>$this->commentID));

                $enoughInfoBehavioral = true;
                foreach ($interruption_from_date as $key => $value) {
                        if ($treatment_termination[$key] == 'no' && $interruption_to_date_status[$key] == 'not_answered') {
                                if (strtotime($value) >= strtotime($drug_issued_date) && strtotime($value) <= strtotime($drug_returned_date)) {
                                        $enoughInfoBehavioral = false;
                                        break;
                                } elseif (strtotime($interruption_to_date[$key]) >= strtotime($drug_issued_date) && strtotime($interruption_to_date[$key]) <= strtotime($drug_returned_date)) {
                                        $enoughInfoBehavioral = false;
                                        break;
                                }
                        }
                }

                $interruptions = array();
                if ($enoughInfoBehavioral) {
echo '11';
                        foreach ($interruption_from_date as $key => $value) {
                                if ($treatment_termination[$key] == 'yes' && $interruption_to_date_status[$key] == 'not_answered') {
                                        $interruption_to_date[$key] = $drug_returned_date;
                                }
                                if (strtotime($value) >= strtotime($drug_issued_date) && strtotime($value) <= strtotime($drug_returned_date)) {
echo '12';
                                        $last_date = strtotime($interruption_to_date[$key]) < strtotime($drug_returned_date) ? $interruption_to_date[$key] : $drug_returned_date;
                                        $start_date = new DateTime($value);
                                        $last_date = new DateTime($last_date);
                                        if ((strtotime($interruption_to_date[$key]) >= strtotime($drug_returned_date)) && (strtotime($value) == strtotime($drug_issued_date))) {
                                                $interruptions[] = (($start_date->diff($last_date,true)->days+1) * 2) - 2;
                                        } elseif (strtotime($interruption_to_date[$key]) >= strtotime($drug_returned_date)) {
                                                $interruptions[] = (($start_date->diff($last_date,true)->days+1) * 2) - 1;
                                        } elseif (strtotime($value) == strtotime($drug_issued_date)) {
                                                $interruptions[] = (($start_date->diff($last_date,true)->days+1) * 2) - 1;
                                        } else {
                                                $interruptions[] = ($start_date->diff($last_date,true)->days+1) * 2;
                                        }
                                } elseif (strtotime($interruption_to_date[$key]) >= strtotime($drug_issued_date) && strtotime($value) <= strtotime($drug_issued_date)) {
                                        $last_date = strtotime($interruption_to_date[$key]) < strtotime($drug_returned_date) ? $interruption_to_date[$key] : $drug_returned_date;
                                        $start_date = new DateTime($drug_issued_date);
                                        $last_date = new DateTime($last_date);
                                        $interruptions[] = (($start_date->diff($last_date,true)->days+1) * 2) - 1;
                                }

                        }
                        foreach ($interruptions as $key => $value) {
                                $expected = $expected - $value;
                        }
                        $scores['behavioral_compliance_evaluation'] = ($taken / $expected) * 100;
                } else {
                        $scores['behavioral_compliance_evaluation'] = null;
                }
        }

        // save scores
        $resultScores = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));
        if($db->isError($resultScores)) {
                return PEAR::raiseError("Could not save total score: ". $resultScores->getMessage());
        }

    }

}
?>

<?php

class NDB_BVL_Instrument_telephone_visit extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $sessionID;
    var $subprojectID;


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

    function setup($commentID = NULL, $page = NULL){
        $this->formType="XIN";
        $this->form = new LorisForm('test_form');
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
        $this->_selectMultipleElements = array("2_a_pain_relievers_su", "2_a_pain_relievers_prn", "2_a_pain_relievers_discontinued", "2_b_histamine_su", "2_b_histamine_prn", "2_b_histamine_discontinued", "2_c_anticoagulant_su", "2_c_anticoagulant_prn", "2_c_anticoagulant_discontinued", "2_d_corticosteroids_su", "2_d_corticosteroids_prn", "2_d_corticosteroids_discontinued", "2_e_reductase_inhibitors_su", "2_e_reductase_inhibitors_prn", "2_e_reductase_inhibitors_discontinued", "2_f_cardiovascular_su", "2_f_cardiovascular_prn", "2_f_cardiovascular_discontinued", "2_g_hormone_replacement_su", "2_g_hormone_replacement_prn", "2_g_hormone_replacement_discontinued", "2_h_vitamins_su", "2_h_vitamins_prn", "2_h_vitamins_discontinued", "2_i_supplements_su", "2_i_supplements_prn", "2_i_supplements_discontinued", "2_j_osteoporosis_su", "2_j_osteoporosis_prn", "2_j_osteoporosis_discontinued", "2_k_thyroid_su", "2_k_thyroid_prn", "2_k_thyroid_discontinued", "2_l_allergy_su", "2_l_allergy_prn", "2_l_allergy_discontinued", "2_m_diabetes_su", "2_m_diabetes_prn", "2_m_diabetes_discontinued", "2_n_corticosteroids_inhalator_su", "2_n_corticosteroids_inhalator_prn", "2_n_corticosteroids_inhalator_discontinued", "2_o_anxiolytics_benzodiazepines_su", "2_o_anxiolytics_benzodiazepines_prn", "2_o_anxiolytics_benzodiazepines_discontinued", "2_p_antidepressants_su", "2_p_antidepressants_prn", "2_p_antidepressants_discontinued", "2_q_alpha_a1_su", "2_q_alpha_a1_prn", "2_q_alpha_a1_discontinued");

        // required fields for data entry completion status
        $this->_requiredElements = array('Examiner', '1_hospitalization');
        $this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'comments'); 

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

        $db =& Database::singleton();
        if (isset($_REQUEST['sessionID'])) {
            $this->sessionID = $_REQUEST['sessionID'];
            $this->subprojectID = $db->pselectOne("SELECT SubprojectID from session where ID=:sid", array("sid"=>$_REQUEST['sessionID']));
        } else {
            //just for current code compatibility
            $this->subprojectID = 2;
        }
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
        if(preg_match("/telephone_visit(_page[0-9]+)/",$this->page,$matches)){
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
        $this->form->addElement('header', 'instrument_title', "Telephone Visit");
        $this->form->addElement("static", null, "</br>");


        // automatically adds examiner & date of administration
        $this->_addMetadataFields();
        $this->form->addElement("static", null, "</br>");


    }

    function _page1(){

        $this->form->addElement("header", null, "Telephone visit 1");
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
        $this->addTextAreaElement("2_h_vitamins_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("2_h_vitamins_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_h_vitamins_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "multivitamins"=>"Multivitamins", "vit_b"=>"Vitamin B (any)", "vit_c"=>"Vitamin C", "vit_d"=>"Vitamin D", "vit_e"=>"Vitamin E", "vit_k"=>"Vitamin K", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_h_vitamins_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("2_h_vitamins_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_h_vitamins_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "multivitamins"=>"Multivitamins", "vit_b"=>"Vitamin B (any)", "vit_c"=>"Vitamin C", "vit_d"=>"Vitamin D", "vit_e"=>"Vitamin E", "vit_k"=>"Vitamin K", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_h_vitamins_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("2_h_vitamins_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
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

        $this->form->addElement("header", null, "Telephone visit 2");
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
        $this->form->addElement("select", "2_l_allergy_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above",/* "diphen_hydramine"=>"Diphen Hydramine (Benadryl)",*/ "loratidine"=>"Loratidine (Claritin)", "fexofenadine"=>"Fexofenadine (Allegra)", "fluticasone_propionate"=>"Fluticasone propionate (Flonase)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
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
        $this->form->addElement("select", "2_o_anxiolytics_benzodiazepines_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "lorazepam"=>"Lorazepam (Ativan)", "temazepam"=>"T?maz?pam (Restoril)", "triazolam"=>"Triazolam (Halcion)", "clonazepam"=>"Clonazepam (Rivotril, Klonopin)", "alprazolam"=>"Alprazolam (Xanax)", "oxazepam"=>"Oxazepam (Serax)", "nitrazepam"=>"Nitrazepam (Mogadon)", "bromazepam"=>"Bromazepam (Lectopam)", "chlordiazepoxide"=>"Chlordiazepoxide (Librium)", "diazepam"=>"Diazepam (Valium)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_o_anxiolytics_benzodiazepines_su_other", $this->indent . $this->indent . "Other SU anxiolytics/Benzodiazepines (specify):", array("2_o_anxiolytics_benzodiazepines_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_o_anxiolytics_benzodiazepines_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "lorazepam"=>"Lorazepam (Ativan)", "temazepam"=>"T?maz?pam (Restoril)", "triazolam"=>"Triazolam (Halcion)", "clonazepam"=>"Clonazepam (Rivotril, Klonopin)", "alprazolam"=>"Alprazolam (Xanax)", "oxazepam"=>"Oxazepam (Serax)", "nitrazepam"=>"Nitrazepam (Mogadon)", "bromazepa"=>"Bromazepam (Lectopam)", "chlordiazepoxide"=>"Chlordiazepoxide (Librium)", "diazepam"=>"Diazepam (Valium)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("2_o_anxiolytics_benzodiazepines_prn_other", $this->indent . $this->indent . "Other PRN anxiolytics/Benzodiazepines (specify):", array("2_o_anxiolytics_benzodiazepines_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "2_o_anxiolytics_benzodiazepines_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "lorazepam"=>"Lorazepam (Ativan)", "temazepam"=>"T?maz?pam (Restoril)", "triazolam"=>"Triazolam (Halcion)", "clonazepam"=>"Clonazepam (Rivotril, Klonopin)", "alprazolam"=>"Alprazolam (Xanax)", "oxazepam"=>"Oxazepam (Serax)", "nitrazepam"=>"Nitrazepam (Mogadon)", "bromazepa"=>"Bromazepam (Lectopam)", "chlordiazepoxide"=>"Chlordiazepoxide (Librium)", "diazepam"=>"Diazepam (Valium)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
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

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "3. Telephone Medical questionnaire"); 

        if ($this->subprojectID != 1) {
            $this->form->addElement("static", null, $this->indent . "Since last visit, has the participant:"); 
            $this->form->addElement("select", "3_medical_questionnaire_a", $this->indent . "a. Had any signs or symptoms suggestive of an ulcer", $this->yesNo); 
            $this->form->addElement("select", "3_medical_questionnaire_b", $this->indent . "b. Been diagnosed with an uncomplicated ulcer", $this->yesNo); 
            $this->form->addElement("select", "3_medical_questionnaire_c", $this->indent . "c. Had a peptic ulcer complicated by perforation, hemorrhage or obstruction", $this->yesNo); 
            $this->form->addElement("static", "3_medical_questionnaire_d", $this->indent . "d. If the participant is currently experiencing any of the following symptoms or has experienced them since last visit, please select yes");
            $this->form->addElement("static", null, "</br>");
            $symptoms = array("drug_allergy"=>"Drug allergic reaction/hypersensitivity", "sinusitis"=>"Sinusitis", "smell_loss"=>"Loss of sense of smell", "pruritis"=>"Pruritis", "urticaria"=>"Urticaria", "pigmentation_changes"=>"Pigmentation changes", "erythema_rash"=>"Erythema multiforme/rash/redness", "bruising"=>"Bruising", "petechiae_purpura"=>"Petechiae/purpura", "epistaxis"=>"Epistaxis", "hemoptysis"=>"Hemoptysis", "hematemesis"=>"Hematemesis", "melena"=>"Melena", "rectal_bleeding"=>"Rectal bleeding", "hematochezia"=>"Hematochezia", "vaginal_bleeding"=>"Vaginal bleeding", "hematuria"=>"Hematuria", "anemia"=>"Anemia", "hemorrhage"=>"Hemorrhage", "urinary_reduction"=>"Sustained reduction in urinary output", "incontinence"=>"Incontinence", "shortness_of_breath"=>"Shortness of breath", "peripheral_oedema"=>"Peripheral oedema", "unexplained_weight_gain"=>"Unexplained weight gain", "unexplained_weight_loss"=>"Unexplained weight loss", "dysphagia"=>"Dysphagia", "dyspepsia"=>"Dyspepsia", "nausea"=>"Nausea", "acid_reflux"=>"Acid reflux", "other_abdominal_pain"=>"Other abdominal pain", "stomatitis_pharyngitis"=>"Stomatitis/pharyngitis", "vomiting"=>"Vomiting", "diarrhea"=>"Diarrhea", "costovertebral_tenderness_back"=>"Costovertebral angle tenderness in back", "lower_back_pain"=>"Lower back pain", "tinnitus"=>"Tinnitus", "dizziness_vertigo"=>"Dizziness/vertigo", "insomnia"=>"Insomnia", "headache"=>"Headache", "numbness_tingling"=>"Numbness/tingling", "tremor_shakiness"=>"Tremor/shakiness", "falls"=>"Falls", "fainting_syncopy"=>"Fainting/syncopy", "uncontrolled_high_blood_pressure"=>"Uncontrolled high blood pressure", "uncontrolled_hyperglycemia"=>"Uncontrolled hyperglycemia", "other_symptom1"=>"Other symptom #1:", "other_symptom2"=>"Other symptom #2:", "other_symptom3"=>"Other symptom #3:", "other_symptom4"=>"Other symptom #4:", "other_symptom5"=>"Other symptom #5:"); 


            foreach($symptoms as $s=>$t) {
                $this->form->addElement("select", $s, $this->indent. $this->indent . $t, array("no"=>"No", "mild"=>"Mild", "moderate"=>"Moderate", "severe"=>"Severe", "not_answered"=>"Not Answered"));
                if ($s == "hemorrhage" || preg_match('/other_symptom/', $s))
                    $this->addTextAreaElement("{$s}_specify", $this->indent . $this->indent . $this->indent . "Specify:", array("{$s}{@}!={@}no"), "Specify symptom if it has been present");
            }
        } else {

            $this->form->addElement("static", "3_medical_questionnaire_d", $this->indent . "If the participant is currently experiencing any of the following symptoms or has experienced them since last visit, please select yes");
            $this->form->addElement("static", null, "</br>");
            $symptoms = array("drug_allergy"=>"Drug allergic reaction/hypersensitivity", "sinusitis"=>"Sinusitis", "smell_loss"=>"Loss of sense of smell", "pruritis"=>"Pruritis", "urticaria"=>"Urticaria", "pigmentation_changes"=>"Pigmentation changes", "erythema_rash"=>"Erythema multiforme/rash/redness", "bruising"=>"Bruising", "petechiae_purpura"=>"Petechiae/purpura", "epistaxis"=>"Epistaxis", "hemoptysis"=>"Hemoptysis", "hematemesis"=>"Hematemesis", "melena"=>"Melena", "rectal_bleeding"=>"Rectal bleeding", "hematochezia"=>"Hematochezia", "vaginal_bleeding"=>"Vaginal bleeding", "hematuria"=>"Hematuria", "anemia"=>"Anemia", "hemorrhage"=>"Hemorrhage", "urinary_reduction"=>"Sustained reduction in urinary output", "incontinence"=>"Incontinence", "shortness_of_breath"=>"Shortness of breath", "peripheral_oedema"=>"Peripheral oedema", "unexplained_weight_gain"=>"Unexplained weight gain", "unexplained_weight_loss"=>"Unexplained weight loss", "dysphagia"=>"Dysphagia", "dyspepsia"=>"Dyspepsia", "nausea"=>"Nausea", "acid_reflux"=>"Acid reflux", "other_abdominal_pain"=>"Other abdominal pain", "stomatitis_pharyngitis"=>"Stomatitis/pharyngitis", "vomiting"=>"Vomiting", "diarrhea"=>"Diarrhea", "costovertebral_tenderness_back"=>"Costovertebral angle tenderness in back", "lower_back_pain"=>"Lower back pain", "tinnitus"=>"Tinnitus", "dizziness_vertigo"=>"Dizziness/vertigo", "insomnia"=>"Insomnia", "headache"=>"Headache", "numbness_tingling"=>"Numbness/tingling", "tremor_shakiness"=>"Tremor/shakiness", "falls"=>"Falls", "fainting_syncopy"=>"Fainting/syncopy", "uncontrolled_high_blood_pressure"=>"Uncontrolled high blood pressure", "uncontrolled_hyperglycemia"=>"Uncontrolled hyperglycemia", "other_symptom1"=>"Other symptom #1:", "other_symptom2"=>"Other symptom #2:", "other_symptom3"=>"Other symptom #3:", "other_symptom4"=>"Other symptom #4:"); 


            foreach($symptoms as $s=>$t) {
                $this->form->addElement("select", $s, $this->indent. $this->indent . $t, array("no"=>"No", "mild"=>"Mild", "moderate"=>"Moderate", "severe"=>"Severe", "not_answered"=>"Not Answered"));
                if ($s == "hemorrhage" || preg_match('/other_symptom/', $s))
                    $this->addTextAreaElement("{$s}_specify", $this->indent . $this->indent . $this->indent . "Specify:", array("{$s}{@}!={@}no"), "Specify symptom if it has been present");
            }
        }

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "4. Since last visit, has the participant:");
        $this->form->addElement("select", "4_new_symptoms", $this->indent . "A. Experienced new symptom(s)?", $this->yesNo);
        $this->form->addElement("select", "4_new_conditions", $this->indent . "B. Beed diagnosed with new diease(s)/condition(s)?", $this->yesNo);
        $this->form->addElement("select", "4_worsened_conditions", $this->indent . "C. Had a pre-existing disease/condition worsen?", $this->yesNo);
        $this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form</i>");
        $this->form->addElement("static", null, "</br>");

        if ($this->subprojectID == 1) {
            $this->form->addElement("select", "5_continue_cohort", "5. At this point, does the participant have any condition(s) that make it medically inappropriate to continue in the cohort?", $this->yesNo);
            $this->form->addElement("static", null, "</br>");

        } elseif ($this->subprojectID == 2) {
            $db =& Database::singleton();
            $visit_label = $db->pselectOne("SELECT Visit_label from session where ID =:sid", array("sid"=>$this->getSessionID()));
            $this->form->addElement("select", "5_ongoing_ae", "After today’s visit, ARE THERE SOME ONGOING ADVERSE EVENTS?", $this->yesNo);
            if ($visit_label != "NAPTL25") {
                $this->XINRegisterRule("5_ongoing_ae", array("5_ongoing_ae{@}=={@}NEVER_REQUIRED"));
            }

            if ($visit_label == "NAPTL25" || $visit_label == "NAPTL30" || $visit_label == "NAPTL42") {
                $this->form->addElement("select", "5_continue_cohort", "5. At this point, does the participant have any condition(s) that make it medically inappropriate to continue in the cohort?", $this->yesNo);
            } else {
                $this->form->addElement("select", "5_continue_trial", "5. At this point, does the participant have any condition(s) that makes it medically inappropriate to continue the Naproxen trial?", $this->yesNo);
                $this->form->addElement("static", null, $this->indent . "<i>If yes, stop drug and fill out Study Treatment Interruption form</i>");
            }
            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("select", "6_drug_compliance", "6. How does participant consider his or her compliance with the study drug?", array(null=>"", "perfect"=>"Perfect", "good"=>"Good", "poor"=>"Poor", "not_answered"=>"Not Answered"));
            if ($visit_label == "NAPTL25") {
                $this->XINRegisterRule("6_drug_compliance", array("6_drug_compliance{@}=={@}NEVER_REQUIRED"));
            }

            //rules for NAPTL30 / NAPTL42 because they are no longer taking study medication
            if ($visit_label == "NAPTL30" || $visit_label == "NAPTL42") {
                $this->XINRegisterRule("3_medical_questionnaire_a", array("3_medical_questionnaire_a{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("3_medical_questionnaire_b", array("3_medical_questionnaire_a{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("3_medical_questionnaire_c", array("3_medical_questionnaire_a{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("6_drug_compliance", array("6_drug_compliance{@}=={@}NEVER_REQUIRED"));
            }

        }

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

<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_baseline extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

    var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
    var $yesNoNA = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_applicable"=>"Not Applicable", "not_answered"=>"Not Answered");
    var $hereOther = array(null=>"", "here"=>"Here", "other"=>"Other", "not_answered"=>"Not Answered");

    /*
       INSERT INTO test_names VALUES ('', 'baseline', 'Baseline Visit', '0', '1', NULL);

       INSERT INTO instrument_subtests VALUES('', 'baseline', 'baseline_page1', 'Baseline Visit', 1);

       INSERT INTO test_battery VALUES ('', 'baseline', '15000', '33000', 'Y', 'Visit', '1');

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
        $this->testName = "baseline";           // test_names.Test_name
        $this->table = 'baseline';              // name of database table corresponding to instrument
        // data keyed by commentID
        $this->commentID = $commentID;

        //The array of dates/timestamps to convert to database dates/timestamps
        //Any HTML_Quickform date elements must be listed here
        $this->dateTimeFields=array("Date_taken", '3_med1', '3_med2', '3_med3', '3_med4', '3_med5');

        //The array of selects with multiple answers allowed
        //Any HTML_Quickform multiple selects must be listed here
        $this->_selectMultipleElements = array("3_a_pain_relievers_su", "3_a_pain_relievers_prn", "3_a_pain_relievers_discontinued", "3_b_histamine_su", "3_b_histamine_prn", "3_b_histamine_discontinued", "3_c_anticoagulant_su", "3_c_anticoagulant_prn", "3_c_anticoagulant_discontinued", "3_d_corticosteroids_su", "3_d_corticosteroids_prn", "3_d_corticosteroids_discontinued", "3_e_reductase_inhibitors_su", "3_e_reductase_inhibitors_prn", "3_e_reductase_inhibitors_discontinued", "3_f_cardiovascular_su", "3_f_cardiovascular_prn", "3_f_cardiovascular_discontinued", "3_g_hormone_replacement_su", "3_g_hormone_replacement_prn", "3_g_hormone_replacement_discontinued", "3_h_vitamins_su", "3_h_vitamins_prn", "3_h_vitamins_discontinued", "3_i_supplements_su", "3_i_supplements_prn", "3_i_supplements_discontinued", "3_j_osteoporosis_su", "3_j_osteoporosis_prn", "3_j_osteoporosis_discontinued", "3_k_thyroid_su", "3_k_thyroid_prn", "3_k_thyroid_discontinued", "3_l_allergy_su", "3_l_allergy_prn", "3_l_allergy_discontinued", "3_m_diabetes_su", "3_m_diabetes_prn", "3_m_diabetes_discontinued", "3_n_corticosteroids_inhalator_su", "3_n_corticosteroids_inhalator_prn", "3_n_corticosteroids_inhalator_discontinued", "3_o_anxiolytics_benzodiazepines_su", "3_o_anxiolytics_benzodiazepines_prn", "3_o_anxiolytics_benzodiazepines_discontinued", "3_p_antidepressants_su", "3_p_antidepressants_prn", "3_p_antidepressants_discontinued", "3_q_alpha_a1_su", "3_q_alpha_a1_prn", "3_q_alpha_a1_discontinued");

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
        if(ereg("baseline(_page[0-9]+)",$this->page,$matches)){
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
        $this->form->addElement('header', 'instrument_title', "Baseline Visit");
        $this->form->addElement("static", null, "</br>");


        // automatically adds examiner & date of administration
        $this->_addMetadataFields();
        $this->form->addElement("static", null, "</br>");


    }

    function _page1(){

        $ages = array_combine(range(30, 110), range(30, 110));
        $ages = array(null=>'') + $ages + array("not_answered"=>"Not Answered");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("header", null, "Baseline Visit 1");
        $this->form->addElement("static", null, "</br>");
        /*$AECommentID = $this->getAE();
          $AEurl = "main.php?test_name=adverse_events&candID=".$_REQUEST['candID']."&sessionID=".$_REQUEST['sessionID']."&commentID=".$AECommentID;//$this->commentID;
          $this->form->addElement("link", null, "<i>If applicable, fill out AE and/or SAE form here after filling out this form and saving your data.</i>", $AEurl, "AE/SAE form");*/
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "1_hospitalization", "1. Since the date of the last visit, has the participant been hospitalized?", $this->yesNo);

        //	$url = "main.php?test_name=adverse_events&candID=".$_REQUEST['candID']."&sessionID=".$_REQUEST['sessionID']."&commentID=".$this->commentID;
        //$this->form->addElement("link", null, $this->indent . "<i>If yes, fill out AE and/or SAE form here >>> </i>", $url, "AE/SAE form");
        $this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form</i>");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "2. Since the date of the last visit, has the participant:"); 
        $this->form->addElement("select", "2_new_symptoms", $this->indent . "a. Experienced new symptom(s)?", $this->yesNo); 
        $this->form->addElement("select", "2_new_conditions", $this->indent . "b. Been diagnosed with new disease(s)/condition(s)?", $this->yesNo);
        $this->form->addElement("select", "2_worsened_condition", $this->indent . "c. Had a pre-existing disease/condition worsened?", $this->yesNo);
        $this->form->addElement("select", "2_undergone_procedure", $this->indent . "d. Undergone a medical procedure (diagnosis or treatment)?", $this->yesNo);

        $db =& Database::singleton();
        $visitLabel = $db->pselectOne("SELECT Visit_label from session where ID =:id", array('id'=>$_REQUEST['sessionID']));
        if ($visitLabel != 'POIEP00') {
            $this->XINRegisterRule("2_undergone_procedure", array("2_undergone_procedure{@}=={@}NEVER_REQUIRED"));
        }

        $this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form</i>");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("select", "3_medication_changes", "3. Since the date of the last visit, have there been changes in the participant's current medication?", $this->yesNo);
        $this->form->addElement("static", null, $this->indent . "<i>If yes, fill out AE and/or SAE form (if required) and/or indicate changes below.</i>");

        //q. a        
        $this->form->addElement("static", null, "a. Is the participant currently taking any non-steroidal anti-inflammatory, pain relieving, or aspirin-containing medications (select all that apply):");        
        $this->form->addElement("select", "3_a_pain_relievers_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "acetaminophen"=>"Acetaminophen (Tylenol)", "acetylsalicylic_acid"=>"Acetylsalicylic Acid (Entrophen, Aspirin)", "celecoxib"=>"Celecoxib (Celebrex)", "ibuprofen"=>"Ibuprofen (Advil, Motrin)", "indomethacin"=>"Indomethacin (Indocid)", "naproxen"=>"Naproxen (Naprosyn, Aleve)", "diclofenac"=>"Diclofenac (Voltaren)", "meloxicam"=>"Meloxicam (Mobicox)", "diclofenac_sodique"=>"Diclofenac sodique - misoprostol (Arthrotec)", "piroxicam"=>"Piroxicam (Feldene)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_a_pain_relievers_su_other", $this->indent . $this->indent . "Other SU (specify):", array("3_a_pain_relievers_su{@}=={@}other"), "This field is required if you specified 'other'");        $this->form->addElement("select", "3_a_pain_relievers_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "acetaminophen"=>"Acetaminophen (Tylenol)", "acetylsalicylic_acid"=>"Acetylsalicylic Acid (Entrophen, Aspirin)", "celecoxib"=>"Celecoxib (Celebrex)", "ibuprofen"=>"Ibuprofen (Advil, Motrin)", "indomethacin"=>"Indomethacin (Indocid)", "naproxen"=>"Naproxen (Naprosyn, Aleve)", "diclofenac"=>"Diclofenac (Voltaren)",
                    "meloxicam"=>"Meloxicam (Mobicox)", "diclofenac_sodique"=>"Diclofenac sodique - misoprostol (Arthrotec)", "piroxicam"=>"Piroxicam (Feldene)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_a_pain_relievers_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("3_a_pain_relievers_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_a_pain_relievers_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "acetaminophen"=>"Acetaminophen (Tylenol)", "acetylsalicylic_acid"=>"Acetylsalicylic Acid (Entrophen, Aspirin)", "celecoxib"=>"Celecoxib (Celebrex)", "ibuprofen"=>"Ibuprofen (Advil, Motrin)", "indomethacin"=>"Indomethacin (Indocid)", "naproxen"=>"Naproxen (Naprosyn, Aleve)", "diclofenac"=>"Diclofenac (Voltaren)", "meloxicam"=>"Meloxicam (Mobicox)", "diclofenac_sodique"=>"Diclofenac sodique - misoprostol (Arthrotec)", "piroxicam"=>"Piroxicam (Feldene)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_a_pain_relievers_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("3_a_pain_relievers_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. b
        $this->form->addElement("static", null, "b. Is the participant currently taking any histamine H2 receptor antagonist/other gastrointestinal medications (select all that apply):");
        $this->form->addElement("select", "3_b_histamine_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above","cimetidine"=>"Cimetidine (Tagamet)", "famotidine"=>"Famotidine (Pepcid)", "lansoprazole"=>"Lansoprazole (Prevacid)", "omeprazole"=>"Omeprazole (Losec)", "ranitidine"=>"Ranitidine (Zantac)", "nexium"=>"Nexium", "patoprazole"=>"Pantoprazole (Pantoloc)", "tums"=>"Tums", "mylanta"=>"Mylanta", "maalox"=>"Maalox", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_b_histamine_su_other", $this->indent . $this->indent . "Other SU (specify):", array("3_b_histamine_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_b_histamine_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above","cimetidine"=>"Cimetidine (Tagamet)", "famotidine"=>"Famotidine (Pepcid)", "lansoprazole"=>"Lansoprazole (Prevacid)", "omeprazole"=>"Omeprazole (Losec)", "ranitidine"=>"Ranitidine (Zantac)", "nexium"=>"Nexium", "patoprazole"=>"Pantoprazole (Pantoloc)", "tums"=>"Tums", "mylanta"=>"Mylanta", "maalox"=>"Maalox", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_b_histamine_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("3_b_histamine_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_b_histamine_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above","cimetidine"=>"Cimetidine (Tagamet)", "famotidine"=>"Famotidine (Pepcid)", "lansoprazole"=>"Lansoprazole (Prevacid)", "omeprazole"=>"Omeprazole (Losec)", "ranitidine"=>"Ranitidine (Zantac)", "nexium"=>"Nexium", "patoprazole"=>"Pantoprazole (Pantoloc)", "tums"=>"Tums", "mylanta"=>"Mylanta", "maalox"=>"Maalox", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_b_histamine_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("3_b_histamine_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. c
        $this->form->addElement("static", null, "c. Is the participant currently taking any anticoagulant/antiplatelet medications (select all that apply):");
        $this->form->addElement("select", "3_c_anticoagulant_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "clopidogrel"=>"Clopidogrel (Plavix)", "heparin"=>"Heparin", "warfarin"=>"Warfarin (Coumadin)", "dipyridamole"=>"Dipyridamole (Aggrenox)", "ticlopidine"=>"Ticlopidine (Ticlid)", "dabigatran"=>"Dabigatran etexilate (Pradax)", " acenocoumaral"=>"Acenocoumaral (Sintrom)", "enoxaparin"=>"Enoxaparin (Lovenox)", "dalteparin"=>"Dalteparin (Fragmin)", "rivaroxaban"=>"Rivaroxaban (Xarelto)",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_c_anticoagulant_su_other", $this->indent . $this->indent . "Other SU (specify):", array("3_c_anticoagulant_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_c_anticoagulant_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "clopidogrel"=>"Clopidogrel (Plavix)", "heparin"=>"Heparin", "warfarin"=>"Warfarin (Coumadin)", "dipyridamole"=>"Dipyridamole (Aggrenox)", "ticlopidine"=>"Ticlopidine (Ticlid)", "dabigatran"=>"Dabigatran etexilate (Pradax)", " acenocoumaral"=>"Acenocoumaral (Sintrom)", "enoxaparin"=>"Enoxaparin (Lovenox)", "dalteparin"=>"Dalteparin (Fragmin)", "rivaroxaban"=>"Rivaroxaban (Xarelto)",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_c_anticoagulant_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("3_c_anticoagulant_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_c_anticoagulant_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "clopidogrel"=>"Clopidogrel (Plavix)", "heparin"=>"Heparin", "warfarin"=>"Warfarin (Coumadin)", "dipyridamole"=>"Dipyridamole (Aggrenox)", "ticlopidine"=>"Ticlopidine (Ticlid)", "dabigatran"=>"Dabigatran etexilate (Pradax)", " acenocoumaral"=>"Acenocoumaral (Sintrom)", "enoxaparin"=>"Enoxaparin (Lovenox)", "dalteparin"=>"Dalteparin (Fragmin)", "rivaroxaban"=>"Rivaroxaban (Xarelto)",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_c_anticoagulant_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("3_c_anticoagulant_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. d
        $this->form->addElement("static", null, "d. Is the participant currently taking any systemic corticosteroids (select all that apply):");
        $this->form->addElement("select", "3_d_corticosteroids_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "betamethasone"=>"Betamethasone sodium (Celestone)", "cortisol"=>"Cortisol", "cortisone"=>"Cortisone", "dexamethasone"=>"Dexamethasone (Decadron)", "hydrocortisone"=>"Hydrocortisone (Hydrocortone)", "methylprednisolone"=>"Methylprednisolone (Solu-medrol)", "prednisone"=>"Prednisone", "prednisolone"=>"Prednisolone (Prelone)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_d_corticosteroids_su_other", $this->indent . $this->indent . "Other SU (specify):", array("3_d_corticosteroids_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_d_corticosteroids_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "betamethasone"=>"Betamethasone sodium (Celestone)", "cortisol"=>"Cortisol", "cortisone"=>"Cortisone", "dexamethasone"=>"Dexamethasone (Decadron)", "hydrocortisone"=>"Hydrocortisone (Hydrocortone)", "methylprednisolone"=>"Methylprednisolone (Solu-medrol)", "prednisone"=>"Prednisone", "prednisolone"=>"Prednisolone (Prelone)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_d_corticosteroids_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("3_d_corticosteroids_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_d_corticosteroids_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "betamethasone"=>"Betamethasone sodium (Celestone)", "cortisol"=>"Cortisol", "cortisone"=>"Cortisone", "dexamethasone"=>"Dexamethasone (Decadron)", "hydrocortisone"=>"Hydrocortisone (Hydrocortone)", "methylprednisolone"=>"Methylprednisolone (Solu-medrol)", "prednisone"=>"Prednisone", "prednisolone"=>"Prednisolone (Prelone)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_d_corticosteroids_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("3_d_corticosteroids_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. e
        $this->form->addElement("static", null, "e. Is the participant currently taking any HMG-CO A reductase inhibitors (Statins) (select all that apply):");
        $this->form->addElement("select", "3_e_reductase_inhibitors_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "atorvastatin_calcium"=>"Atorvastatin calcium (Lipitor)", "simvastatin"=>"Simvastatin (Zocor)", "pravastatin_sodium"=>"Pravastatin sodium (Pravachol)", "lovastatin"=>"Lovastatin (Mevacor)", "fluvastatin_sodium"=>"Fluvastatin sodium (Lescol)", /*"lovastatin2"=>"Lovastatin (Advicor)",*/ "fenofibrate"=>"Fenofibrate (Tricor)", "cholestyramine"=>"Cholestyramine (Questran)", "gemfibrozil"=>"Gemfibrozil (Lopid)", "rosuvastatin"=>"Rosuvastatin (Crestor)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_e_reductase_inhibitors_su_other", $this->indent . $this->indent . "Other SU (specify):", array("3_e_reductase_inhibitors_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_e_reductase_inhibitors_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "atorvastatin_calcium"=>"Atorvastatin calcium (Lipitor)", "simvastatin"=>"Simvastatin (Zocor)", "pravastatin_sodium"=>"Pravastatin sodium (Pravachol)", "lovastatin"=>"Lovastatin (Mevacor)", "fluvastatin_sodium"=>"Fluvastatin sodium (Lescol)", /*"lovastatin2"=>"Lovastatin (Advicor)",*/ "fenofibrate"=>"Fenofibrate (Tricor)", "cholestyramine"=>"Cholestyramine (Questran)", "gemfibrozil"=>"Gemfibrozil (Lopid)", "rosuvastatin"=>"Rosuvastatin (Crestor)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_e_reductase_inhibitors_prn_other", $this->indent . $this->indent . "Other PRN (specify):", array("3_e_reductase_inhibitors_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_e_reductase_inhibitors_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "atorvastatin_calcium"=>"Atorvastatin calcium (Lipitor)", "simvastatin"=>"Simvastatin (Zocor)", "pravastatin_sodium"=>"Pravastatin sodium (Pravachol)", "lovastatin"=>"Lovastatin (Mevacor)", "fluvastatin_sodium"=>"Fluvastatin sodium (Lescol)", /*"lovastatin2"=>"Lovastatin (Advicor)",*/ "fenofibrate"=>"Fenofibrate (Tricor)", "cholestyramine"=>"Cholestyramine (Questran)", "gemfibrozil"=>"Gemfibrozil (Lopid)", "rosuvastatin"=>"Rosuvastatin (Crestor)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_e_reductase_inhibitors_discontinued_other", $this->indent . $this->indent . "Other discontinued (specify):", array("3_e_reductase_inhibitors_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. f
        $this->form->addElement("static", null, "f. Is the participant currently taking any cardiovascular/antihypertensive medications (select all that apply):");
        $this->form->addElement("select", "3_f_cardiovascular_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "amlodipine_besylate"=>"Amlodipine besylate (Norvasc)", "atenol"=>"Atenolol (Tenormin)", "captopril"=>"Captopril (Capoten)", "clonidine"=>"Clonidine (Catapress)", "digoxin"=>"Digoxin (Lanoxin)", "diltiazem"=>"Diltiazem (Cardizem)", "doxazosin"=>"Doxazosin (Cardura)", "enalapril"=>"Enalapril (Vasotec)", "felodipine"=>"Felodipine (Plendil)", "furosemide"=>"Furosemide (Lasix)", "hydrochlorothiazide"=>"Hydrochlorothiazide (Hydrodiuril)", "hydrochlorothiazide_triamterene"=>"Hydrochlorothiazide+triamterene (Diazyde)", "lisinopril"=>"Lisinopril (Prinivil, Zestril)", "lozartan_potassium"=>"Lozartan potassium (Cozaar)", "lozartan_potassium_hydrochlorothiazide"=>"Lozartan potassium with hydrochlorothiazide (Hyzaar)", "metoprolol"=>"Metoprolol (Lopressor)", "nifedipine"=>"Nifedipine (Procardia, Adalat)", "propanolol"=>"Propanolol (Inderal)", "quinapril"=>"Quinapril (Accupril)", "terazosin"=>"Terazosin (Hytrin)", "valsartan"=>"Valsartan (Diovan)", "candesartan"=>"Candesartan (Atacand)", "verapamil"=>"Verapamil (Isoptin)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_f_cardiovascular_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("3_f_cardiovascular_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_f_cardiovascular_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "amlodipine_besylate"=>"Amlodipine besylate (Norvasc)", "atenol"=>"Atenolol (Tenormin)", "captopril"=>"Captopril (Capoten)", "clonidine"=>"Clonidine (Catapress)", "digoxin"=>"Digoxin (Lanoxin)", "diltiazem"=>"Diltiazem (Cardizem)", "doxazosin"=>"Doxazosin (Cardura)", "enalapril"=>"Enalapril (Vasotec)", "felodipine"=>"Felodipine (Plendil)", "furosemide"=>"Furosemide (Lasix)", "hydrochlorothiazide"=>"Hydrochlorothiazide (Hydrodiuril)", "hydrochlorothiazide_triamterene"=>"Hydrochlorothiazide+triamterene (Diazyde)", "lisinopril"=>"Lisinopril (Prinivil, Zestril)", "lozartan_potassium"=>"Lozartan potassium (Cozaar)", "lozartan_potassium_hydrochlorothiazide"=>"Lozartan potassium with hydrochlorothiazide (Hyzaar)", "metoprolol"=>"Metoprolol (Lopressor)", "nifedipine"=>"Nifedipine (Procardia, Adalat)", "propanolol"=>"Propanolol (Inderal)", "quinapril"=>"Quinapril (Accupril)", "terazosin"=>"Terazosin (Hytrin)", "valsartan"=>"Valsartan (Diovan)", "candesartan"=>"Candesartan (Atacand)", "verapamil"=>"Verapamil (Isoptin)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_f_cardiovascular_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("3_f_cardiovascular_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_f_cardiovascular_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "amlodipine_besylate"=>"Amlodipine besylate (Norvasc)", "atenol"=>"Atenolol (Tenormin)", "captopril"=>"Captopril (Capoten)", "clonidine"=>"Clonidine (Catapress)", "digoxin"=>"Digoxin (Lanoxin)", "diltiazem"=>"Diltiazem (Cardizem)", "doxazosin"=>"Doxazosin (Cardura)", "enalapril"=>"Enalapril (Vasotec)", "felodipine"=>"Felodipine (Plendil)", "furosemide"=>"Furosemide (Lasix)", "hydrochlorothiazide"=>"Hydrochlorothiazide (Hydrodiuril)", "hydrochlorothiazide_triamterene"=>"Hydrochlorothiazide+triamterene (Diazyde)", "lisinopril"=>"Lisinopril (Prinivil, Zestril)", "lozartan_potassium"=>"Lozartan potassium (Cozaar)", "lozartan_potassium_hydrochlorothiazide"=>"Lozartan potassium with hydrochlorothiazide (Hyzaar)", "metoprolol"=>"Metoprolol (Lopressor)", "nifedipine"=>"Nifedipine (Procardia, Adalat)", "propanolol"=>"Propanolol (Inderal)", "quinapril"=>"Quinapril (Accupril)", "terazosin"=>"Terazosin (Hytrin)", "valsartan"=>"Valsartan (Diovan)", "candesartan"=>"Candesartan (Atacand)", "verapamil"=>"Verapamil (Isoptin)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_f_cardiovascular_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("3_f_cardiovascular_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. g
        $this->form->addElement("static", null, "g. Is the participant currently taking any oestrogen or hormone replacement therapy or selective oestrogens receptor modulators (select all that apply):");
        $this->form->addElement("select", "3_g_hormone_replacement_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "conjugated_oestrogens"=>"Conjugated oestrogens (Premarin)", "raloxifene"=>"Raloxifene (Evista)", "tamoxifen"=>"Tamoxifen (Tamofen, Nolvadex)", "medroxyprogesteron_acetate"=>"Medroxyprogesteron acetate (Provera)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_g_hormone_replacement_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("3_g_hormone_replacement_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_g_hormone_replacement_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "conjugated_oestrogens"=>"Conjugated oestrogens (Premarin)", "raloxifene"=>"Raloxifene (Evista)", "tamoxifen"=>"Tamoxifen (Tamofen, Nolvadex)", "medroxyprogesteron_acetate"=>"Medroxyprogesteron acetate (Provera)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_g_hormone_replacement_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("3_g_hormone_replacement_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_g_hormone_replacement_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "conjugated_oestrogens"=>"Conjugated oestrogens (Premarin)", "raloxifene"=>"Raloxifene (Evista)", "tamoxifen"=>"Tamoxifen (Tamofen, Nolvadex)", "medroxyprogesteron_acetate"=>"Medroxyprogesteron acetate (Provera)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_g_hormone_replacement_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("3_g_hormone_replacement_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. h
        $this->form->addElement("static", null, "h. Is the participant currently taking any vitamins (select all that apply):");
        $this->form->addElement("select", "3_h_vitamins_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "multivitamins"=>"Multivitamins", "vit_b"=>"Vitamin B (any)", "vit_c"=>"Vitamin C", "vit_d"=>"Vitamin D", "vit_e"=>"Vitamin E", "vit_k"=>"Vitamin K", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->form->addElement("select", "3_h_vitamins_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "multivitamins"=>"Multivitamins", "vit_b"=>"Vitamin B (any)", "vit_c"=>"Vitamin C", "vit_d"=>"Vitamin D", "vit_e"=>"Vitamin E", "vit_k"=>"Vitamin K", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->form->addElement("select", "3_h_vitamins_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "multivitamins"=>"Multivitamins", "vit_b"=>"Vitamin B (any)", "vit_c"=>"Vitamin C", "vit_d"=>"Vitamin D", "vit_e"=>"Vitamin E", "vit_k"=>"Vitamin K", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        //      $this->addTextAreaElement("8_vitamins_other", $this->indent . "Other vitamins (specify):", array("8_vitamins{@}=={@}other"), "This field is required if you specified 'other'");

        //q. i
        $this->form->addElement("static", null, "i. Is the participant currently taking any supplements (select all that apply):");
        $this->form->addElement("select", "3_i_supplements_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "beta_carotene"=>"Beta-carotene", "calcium"=>"Calcium (any form)", "chondroitin"=>"Chondroitin", "cod_liver_oil"=>"Cod liver oil", "echinacea"=>"Echinacea", "fish_oil"=>"Fish oil", "flax_seed_oil"=>"Flax seed oil", "garlic"=>"Garlic", "gingko_biloba"=>"Gingko biloba", "glucosamine"=>"Glucosamine (any form)", "iron"=>"Iron", "magnesium"=>"Magnesium", "potassium"=>"Potassium (any form)", "selenium"=>"Selenium", "zinc"=>"Zinc", "coenzyme_q10"=>"Coenzyme Q10", "folic_acid"=>"Folic acid",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_i_supplements_su_other", $this->indent . $this->indent . "Other SU supplement (specify):", array("3_i_supplements_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_i_supplements_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "beta_carotene"=>"Beta-carotene", "calcium"=>"Calcium (any form)", "chondroitin"=>"Chondroitin", "cod_liver_oil"=>"Cod liver oil", "echinacea"=>"Echinacea", "fish_oil"=>"Fish oil", "flax_seed_oil"=>"Flax seed oil", "garlic"=>"Garlic", "gingko_biloba"=>"Gingko biloba", "glucosamine"=>"Glucosamine (any form)", "iron"=>"Iron", "magnesium"=>"Magnesium", "potassium"=>"Potassium (any form)", "selenium"=>"Selenium", "zinc"=>"Zinc", "coenzyme_q10"=>"Coenzyme Q10", "folic_acid"=>"Folic acid",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_i_supplements_prn_other", $this->indent . $this->indent . "Other PRN supplement (specify):", array("3_i_supplements_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_i_supplements_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "beta_carotene"=>"Beta-carotene", "calcium"=>"Calcium (any form)", "chondroitin"=>"Chondroitin", "cod_liver_oil"=>"Cod liver oil", "echinacea"=>"Echinacea", "fish_oil"=>"Fish oil", "flax_seed_oil"=>"Flax seed oil", "garlic"=>"Garlic", "gingko_biloba"=>"Gingko biloba", "glucosamine"=>"Glucosamine (any form)", "iron"=>"Iron", "magnesium"=>"Magnesium", "potassium"=>"Potassium (any form)", "selenium"=>"Selenium", "zinc"=>"Zinc", "coenzyme_q10"=>"Coenzyme Q10", "folic_acid"=>"Folic acid",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_i_supplements_discontinued_other", $this->indent . $this->indent . "Other discontinued supplement (specify):", array("3_i_supplements_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. j
        $this->form->addElement("static", null, "j. Is the participant currently taking any osteoporosis medications (select all that apply):");
        $this->form->addElement("select", "3_j_osteoporosis_su", $this->indent . "Sustained Use (SU):",  array(null=>"", "none"=>"None of the above", "alendronate"=>"Alendronate (Fosamax)", "risedronate"=>"Risedronate (Actonel)", "raloxifene"=>"Raloxifene (Evista)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_j_osteoporosis_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("3_j_osteoporosis_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_j_osteoporosis_prn", $this->indent . "Per-need Use (PRN):",  array(null=>"", "none"=>"None of the above", "alendronate"=>"Alendronate (Fosamax)", "risedronate"=>"Risedronate (Actonel)", "raloxifene"=>"Raloxifene (Evista)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_j_osteoporosis_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("3_j_osteoporosis_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_j_osteoporosis_discontinued", $this->indent . "Discontinued:",  array(null=>"", "none"=>"None of the above", "alendronate"=>"Alendronate (Fosamax)", "risedronate"=>"Risedronate (Actonel)", "raloxifene"=>"Raloxifene (Evista)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_j_osteoporosis_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("3_j_osteoporosis_discontinued{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("static", null, "</br>");

    }

    function _page2(){

        $ages = array_combine(range(30, 110), range(30, 110));
        $ages = array(null=>'') + $ages + array("not_answered"=>"Not Answered");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("header", null, "Baseline Visit 2");
        $this->form->addElement("static", null, "</br>");

        //q. k
        $this->form->addElement("static", null, "k. Is the participant currently taking any thyroid medications (select all that apply):");
        $this->form->addElement("select", "3_k_thyroid_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "levothyroxine_sodium"=>"Levothyroxine sodium (Synthroid)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_k_thyroid_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("3_k_thyroid_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_k_thyroid_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "levothyroxine_sodium"=>"Levothyroxine sodium (Synthroid)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_k_thyroid_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("3_k_thyroid_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_k_thyroid_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "levothyroxine_sodium"=>"Levothyroxine sodium (Synthroid)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_k_thyroid_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("3_k_thyroid_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. l
        $this->form->addElement("static", null, "l. Is the participant currently taking any allergy medications (select all that apply):");
        $this->form->addElement("select", "3_l_allergy_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", /*"diphen_hydramine"=>"Diphen Hydramine (Benadryl)",*/ "loratidine"=>"Loratidine (Claritin)", "fexofenadine"=>"Fexofenadine (Allegra)", "fluticasone_propionate"=>"Fluticasone propionate (Flonase)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_l_allergy_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("3_l_allergy_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_l_allergy_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", /*"diphen_hydramine"=>"Diphen Hydramine (Benadryl)",*/ "loratidine"=>"Loratidine (Claritin)", "fexofenadine"=>"Fexofenadine (Allegra)", "fluticasone_propionate"=>"Fluticasone propionate (Flonase)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_l_allergy_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("3_l_allergy_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_l_allergy_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", /*"diphen_hydramine"=>"Diphen Hydramine (Benadryl)",*/ "loratidine"=>"Loratidine (Claritin)", "fexofenadine"=>"Fexofenadine (Allegra)", "fluticasone_propionate"=>"Fluticasone propionate (Flonase)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_l_allergy_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("3_l_allergy_discontinued{@}=={@}other"), "This field is required if you specified 'other'");


        //q. m
        $this->form->addElement("static", null, "m. Is the participant currently taking any medications for diabetes (select all that apply):");
        $this->form->addElement("select", "3_m_diabetes_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "glucophage"=>"Glucophage", "glyburide"=>"Glyburide (Diabeta)", "insulin"=>"Insulin", "gliclazide"=>"Gliclazide (Diamicron)", "repaglinide"=>"Repaglinide (GlucoNorm)", "acarbose"=>"Acarbose (Prandase)", "sitabliptin"=>"Sitabliptin (Januvia)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '8'");
        $this->addTextAreaElement("3_m_diabetes_su_other", $this->indent . $this->indent . "Other SU medication (specify):", array("3_m_diabetes_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_m_diabetes_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "glucophage"=>"Glucophage", "glyburide"=>"Glyburide (Diabeta)", "insulin"=>"Insulin", "gliclazide"=>"Gliclazide (Diamicron)", "repaglinide"=>"Repaglinide (GlucoNorm)", "acarbose"=>"Acarbose (Prandase)", "sitabliptin"=>"Sitabliptin (Januvia)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '8'");
        $this->addTextAreaElement("3_m_diabetes_prn_other", $this->indent . $this->indent . "Other PRN medication (specify):", array("3_m_diabetes_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_m_diabetes_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "glucophage"=>"Glucophage", "glyburide"=>"Glyburide (Diabeta)", "insulin"=>"Insulin", "gliclazide"=>"Gliclazide (Diamicron)", "repaglinide"=>"Repaglinide (GlucoNorm)", "acarbose"=>"Acarbose (Prandase)", "sitabliptin"=>"Sitabliptin (Januvia)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '8'");
        $this->addTextAreaElement("3_m_diabetes_discontinued_other", $this->indent . $this->indent . "Other discontinued medication (specify):", array("3_m_diabetes_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. n
        $this->form->addElement("static", null, "n. Is the participant currently taking any corticosteroids inhalator (select all that apply):");
        $this->form->addElement("select", "3_n_corticosteroids_inhalator_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "fluticasone"=>"Fluticasone (Flovent, Flovent Rotadisk)", "budesonide"=>"Budesonide (Pulmicort, Pulmicort turbuhaler, Symbicort)", "beclomethasone"=>"Beclomethasone (Beclovent, Becloforte, Vanceril)", "triamcinolone"=>"Triamcinolone (Azmacort)", "beclomethasone_dipropionate"=>"Beclomethasone Dipropionate (QVAR)", "mometasone_fuorate"=>"Mometasone Fuorate / Formoterol Fumarate Dihydrate (Zenhale)", "fluticasone_propionate"=>"Fluticasone Propionate  (Advair)", "ciclesonide"=>"Ciclesonide (Omnaris)", "beclomethasone_beconase"=>"Beclomethasone (Beconase)", "fusidic_acid"=>"Fusidic acid (Fucidin) (cream)", "hydrocortisone_acetate"=>"Hydrocortisone acetate (Uremol HC, HemCort, Anusol)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_n_corticosteroids_inhalator_su_other", $this->indent . $this->indent . "Other SU inhalator (specify):", array("3_n_corticosteroids_inhalator_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_n_corticosteroids_inhalator_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "fluticasone"=>"Fluticasone (Flovent, Flovent Rotadisk)", "budesonide"=>"Budesonide (Pulmicort, Pulmicort turbuhaler, Symbicort)", "beclomethasone"=>"Beclomethasone (Beclovent, Becloforte, Vanceril)", "triamcinolone"=>"Triamcinolone (Azmacort)", "beclomethasone_dipropionate"=>"Beclomethasone Dipropionate (QVAR)", "mometasone_fuorate"=>"Mometasone Fuorate / Formoterol Fumarate Dihydrate (Zenhale)", "fluticasone_propionate"=>"Fluticasone Propionate  (Advair)", "ciclesonide"=>"Ciclesonide (Omnaris)", "beclomethasone_beconase"=>"Beclomethasone (Beconase)", "fusidic_acid"=>"Fusidic acid (Fucidin) (cream)", "hydrocortisone_acetate"=>"Hydrocortisone acetate (Uremol HC, HemCort, Anusol)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_n_corticosteroids_inhalator_prn_other", $this->indent . $this->indent . "Other PRN inhalator (specify):", array("3_n_corticosteroids_inhalator_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_n_corticosteroids_inhalator_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "fluticasone"=>"Fluticasone (Flovent, Flovent Rotadisk)", "budesonide"=>"Budesonide (Pulmicort, Pulmicort turbuhaler, Symbicort)", "beclomethasone"=>"Beclomethasone (Beclovent, Becloforte, Vanceril)", "triamcinolone"=>"Triamcinolone (Azmacort)", "beclomethasone_dipropionate"=>"Beclomethasone Dipropionate (QVAR)", "mometasone_fuorate"=>"Mometasone Fuorate / Formoterol Fumarate Dihydrate (Zenhale)", "fluticasone_propionate"=>"Fluticasone Propionate  (Advair)", "ciclesonide"=>"Ciclesonide (Omnaris)", "beclomethasone_beconase"=>"Beclomethasone (Beconase)", "fusidic_acid"=>"Fusidic acid (Fucidin) (cream)", "hydrocortisone_acetate"=>"Hydrocortisone acetate (Uremol HC, HemCort, Anusol)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_n_corticosteroids_inhalator_discontinued_other", $this->indent . $this->indent . "Other discontinued inhalator (specify):", array("3_n_corticosteroids_inhalator_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. o
        $this->form->addElement("static", null, "o. Is the participant currently taking any anxiolytics/Benzodiazepines (select all that apply):");
        $this->form->addElement("select", "3_o_anxiolytics_benzodiazepines_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "lorazepam"=>"Lorazepam (Ativan)", "temazepam"=>"Temazepam (Restoril)", "triazolam"=>"Triazolam (Halcion)", "clonazepam"=>"Clonazepam (Rivotril, Klonopin)", "alprazolam"=>"Alprazolam (Xanax)", "oxazepam"=>"Oxazepam (Serax)", "nitrazepam"=>"Nitrazepam (Mogadon)", "bromazepam"=>"Bromazepam (Lectopam)", "chlordiazepoxide"=>"Chlordiazepoxide (Librium)", "diazepam"=>"Diazepam (Valium)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_o_anxiolytics_benzodiazepines_su_other", $this->indent . $this->indent . "Other SU anxiolytics/Benzodiazepines (specify):", array("3_o_anxiolytics_benzodiazepines_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_o_anxiolytics_benzodiazepines_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "lorazepam"=>"Lorazepam (Ativan)", "temazepam"=>"Temazepam (Restoril)", "triazolam"=>"Triazolam (Halcion)", "clonazepam"=>"Clonazepam (Rivotril, Klonopin)", "alprazolam"=>"Alprazolam (Xanax)", "oxazepam"=>"Oxazepam (Serax)", "nitrazepam"=>"Nitrazepam (Mogadon)", "bromazepa"=>"Bromazepam (Lectopam)", "chlordiazepoxide"=>"Chlordiazepoxide (Librium)", "diazepam"=>"Diazepam (Valium)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_o_anxiolytics_benzodiazepines_prn_other", $this->indent . $this->indent . "Other PRN anxiolytics/Benzodiazepines (specify):", array("3_o_anxiolytics_benzodiazepines_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_o_anxiolytics_benzodiazepines_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "lorazepam"=>"Lorazepam (Ativan)", "temazepam"=>"Temazepam (Restoril)", "triazolam"=>"Triazolam (Halcion)", "clonazepam"=>"Clonazepam (Rivotril, Klonopin)", "alprazolam"=>"Alprazolam (Xanax)", "oxazepam"=>"Oxazepam (Serax)", "nitrazepam"=>"Nitrazepam (Mogadon)", "bromazepa"=>"Bromazepam (Lectopam)", "chlordiazepoxide"=>"Chlordiazepoxide (Librium)", "diazepam"=>"Diazepam (Valium)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_o_anxiolytics_benzodiazepines_discontinued_other", $this->indent . $this->indent . "Other discontinued anxiolytics/Benzodiazepines (specify):", array("3_o_anxiolytics_benzodiazepines_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. p
        $this->form->addElement("static", null, "p. Is the participant currently taking any antidepressants/Selective Serotonin Reuptake Inhibitors (SSRI) (select all that apply):");
        $this->form->addElement("select", "3_p_antidepressants_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "venlafaxine"=>"Venlafaxine (Effexor)", "citalopram"=>"Citalopram (Celexa)", "paroxetine"=>"Paroxetine (Paxil)", "sertaline"=>"Sertaline (Zoloft)", "bupropion"=>"Bupropion (Wellbutrin)", "mirtazipine"=>"Mirtazipine (Remeron)", "fluoxetine"=>"Fluoxetine (Prozac)", "duloxetine"=>"Duloxetine (Cymbalta)", "escitalopram"=>"Escitalopram (Cipralex)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_p_antidepressants_su_other", $this->indent . $this->indent . "Other SU antidepressants (specify):", array("3_p_antidepressants_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_p_antidepressants_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "venlafaxine"=>"Venlafaxine (Effexor)", "citalopram"=>"Citalopram (Celexa)", "paroxetine"=>"Paroxetine (Paxil)", "sertaline"=>"Sertaline (Zoloft)", "bupropion"=>"Bupropion (Wellbutrin)", "mirtazipine"=>"Mirtazipine (Remeron)", "fluoxetine"=>"Fluoxetine (Prozac)", "duloxetine"=>"Duloxetine (Cymbalta)", "escitalopram"=>"Escitalopram (Cipralex)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_p_antidepressants_prn_other", $this->indent . $this->indent . "Other PRN antidepressants (specify):", array("3_p_antidepressants_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_p_antidepressants_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "venlafaxine"=>"Venlafaxine (Effexor)", "citalopram"=>"Citalopram (Celexa)", "paroxetine"=>"Paroxetine (Paxil)", "sertaline"=>"Sertaline (Zoloft)", "bupropion"=>"Bupropion (Wellbutrin)", "mirtazipine"=>"Mirtazipine (Remeron)", "fluoxetine"=>"Fluoxetine (Prozac)", "duloxetine"=>"Duloxetine (Cymbalta)", "escitalopram"=>"Escitalopram (Cipralex)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_p_antidepressants_discontinued_other", $this->indent . $this->indent . "Other discontinued antidepressants (specify):", array("3_p_antidepressants_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. q
        $this->form->addElement("static", null, "q. Is the participant currently taking any Alpha 1A receptor antagonists/5¿-reductase inhibitors/benign prostatic hyperplasia (select all that apply):");
        $this->form->addElement("select", "3_q_alpha_a1_su", $this->indent . "Sustained Use (SU):", array(null=>"", "none"=>"None of the above", "tamsulosine"=>"Tamsulosine (Flomax)", "finasteride"=>"Finasteride (Proscar)", "dutasteride"=>"Dutasteride (Avodart)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_q_alpha_a1_su_other", $this->indent . $this->indent . "Other SU Alpha 1A receptor antagonists (specify):", array("3_q_alpha_a1_su{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_q_alpha_a1_prn", $this->indent . "Per-need Use (PRN):", array(null=>"", "none"=>"None of the above", "tamsulosine"=>"Tamsulosine (Flomax)", "finasteride"=>"Finasteride (Proscar)", "dutasteride"=>"Dutasteride (Avodart)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_q_alpha_a1_prn_other", $this->indent . $this->indent . "Other PRN Alpha 1A receptor antagonists (specify):", array("3_q_alpha_a1_prn{@}=={@}other"), "This field is required if you specified 'other'");
        $this->form->addElement("select", "3_q_alpha_a1_discontinued", $this->indent . "Discontinued:", array(null=>"", "none"=>"None of the above", "tamsulosine"=>"Tamsulosine (Flomax)", "finasteride"=>"Finasteride (Proscar)", "dutasteride"=>"Dutasteride (Avodart)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->addTextAreaElement("3_q_alpha_a1_discontinued_other", $this->indent . $this->indent . "Other discontinued Alpha 1A receptor antagonists (specify):", array("3_q_alpha_a1_discontinued{@}=={@}other"), "This field is required if you specified 'other'");

        //q. r
        $this->addTextAreaElement("3_r_su_other", "r. Is the participant is taking any other SU medications/supplements (specify):", array("3_r_su_other{@}=={@}NEVER_REQUIRED"));
        $this->addTextAreaElement("3_r_prn_other", $this->indent . "Is the participant is taking any other PRN medications/supplements (specify):", array("3_r_prn_other{@}=={@}NEVER_REQUIRED"));
        $this->addTextAreaElement("3_r_discontinued_other", $this->indent . "Has the participant discontinued any other medications/supplements (specify):", array("3_r_discontinued_other{@}=={@}NEVER_REQUIRED"));

/*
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
*/

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "4. Blood collection");
        $this->form->addElement("select", "4_a_blood_labs", $this->indent . "a. Was blood collected for routine labs at this visit?", $this->yesNo);
        $this->addTextAreaElement("4_blood_labs_specify", $this->indent . $this->indent . "If no, reason: ", array("4_a_blood_labs{@}=={@}no"), "Required if not collected");
        $this->form->addElement("select", "4_b_blood_biosamples", $this->indent . "b. Was blood collected for biosamples at this visit?", $this->yesNo);
        $this->addTextAreaElement("4_blood_biosamples_specify", $this->indent . $this->indent . "If no, reason: ", array("4_b_blood_biosamples{@}=={@}no"), "Required if not collected");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("static", null, "5. Urine collection");
        $this->form->addElement("select", "5_a_urinalysis_chemstrip", $this->indent . "a. Was urinalysis by Chemstrip done at this visit?", $this->yesNo);
        $this->addTextAreaElement("5_a_urinalysis_chemstrip_specify", $this->indent . $this->indent . "If no, reason: ", array("5_a_urinalysis_chemstrip{@}=={@}no"), "Required if not collected");
        $this->form->addElement("select", "5_b_urinalysis_biosamples", $this->indent . "b. Was urine collected for biosamples at this visit?", $this->yesNo);
        $this->addTextAreaElement("5_b_urinalysis_biosamples_specify", $this->indent . $this->indent . "If no, reason: ", array("5_b_urinalysis_biosamples{@}=={@}no"), "Required if not collected");
        $this->form->addElement("select", "5_glucose", $this->indent . $this->indent . "Glucose:", array(null=>"", "normal"=>"Normal", "50"=>"50mg/dl", "100"=>"100mg/dl", "300"=>"300mg/dl", "1000"=>"1000mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "5_protein", $this->indent . $this->indent . "Protein:", array(null=>"", "negative"=>"Negative", "30"=>"+30mg/dl", "100"=>"+100mg/dl", "500"=>"+500mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("5_glucose", array("5_urinalysis_chemstrip{@}=={@}yes"), "Required if urinalysis done");
        $this->XINRegisterRule("5_protein", array("5_urinalysis_chemstrip{@}=={@}yes"), "Required if urinalysis done");
        $this->form->addElement("static", null, "</br>");

        $db =& Database::singleton();
        $visitLabel = $db->pselectOne("SELECT Visit_label from session where ID =:id", array('id'=>$_REQUEST['sessionID']));

        $this->form->addElement("select", "6_EKG", "6. Was resting EKG done at this visit? (Answer only if done)", $this->yesNo);
        $this->form->addElement("select", "EKG_yes_location", "If Yes:", $this->hereOther);
        $this->XINRegisterRule("EKG_yes_location", array("6_EKG{@}=={@}yes"), "Required if yes");
        $this->addTextAreaElement("EKG_yes_location_specify", $this->indent . "Specify:", array("EKG_yes_location_specify{@}=={@}NEVER_REQUIRED"));
        $this->addTextAreaElement("6_EKG_no_reason", $this->indent . "If no, reason:", array("6_EKG{@}=={@}no"), "Required if you specified 'no'"); 
        $this->form->addElement("select", "6_EKG_result", $this->indent . "If yes, is resting EKG:", array(null=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered")); 
        $this->XINRegisterRule("6_EKG_result", array("6_EKG{@}=={@}yes"), "Required if EKG done");
        $this->addTextAreaElement("6_EKG_abnormal", $this->indent . "If abnormal, interpretation:", array("6_EKG_result{@}=={@}abnormal"), "Required if abnormal result"); 

        $this->form->addElement("static", null, "</br>");
        $this->addTextElement("QTcB_interval", "QTcB interval*:");
        $this->form->addElement("static", null, "Please enter this BL QTcB value in the Eligibility form to obtain the value of reference for the study.");
        $this->form->addElement("static", null, "Abnormal if: Male > 450 msec, Female  470 msec");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("static", null, "7. Blood pressure");
        $this->addTextElement("bp_systolic", $this->indent . "Systolic:");
        $this->addTextElement("bp_diastolic", $this->indent . "Diastolic:");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "8_bp_normal", "8. Are the BP values recorded considered to be in the normal range?", $this->yesNo); 
        if ($visitLabel != 'POIEP00') {
            $this->form->addElement("static", null, $this->indent . "<i>If no, report as an AE.</i>");
        }
        $this->form->addElement("static", null, "[Probucol]If out of range: Measure BP again after 5 minute rest.");
        $this->addTextElement("bp_systolic_out_of_range", $this->indent . "Systolic:");
        $this->addTextElement("bp_diastolic_out_of_range", $this->indent . "Diastolic:");
        if ($visitLabel == 'POIEP00') {
            $this->form->addElement("static", null, $this->indent . "<i>If, the two measures are both out of range, report as an AE.</i>");
        }

        $this->form->addElement("static", null, "</br>");
        $this->addTextElement("9_pulse", "9. Pulse (?/min):"); 
        $this->form->addElement("select", "9_pulse_regularity", $this->indent . "Is pulse regular or irregular?", array(null=>"", "regular"=>"Regular", "irregular"=>"Irregular", "not_answered"=>"Not Answered"));
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "10. Neuropsychometric Testing (please fill out AD8 and RBANS forms)");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("header", null, "<b>Neuroimaging Study</b>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "11_neuroimaging_a", "11. A. Has participant signed consent for the imaging study at enrollment?", $this->yesNo);
        $this->addTextAreaElement("11_neuroimaging_a_reason", $this->indent . $this->indent . "If no, reason:", array("11_neuroimaging_a{@}=={@}no"), "Required if no signed consent");
        $this->form->addElement("select", "11_neuroimaging_b", $this->indent . "B. Is participant willing to have second part of MRI Scan today?", $this->yesNo);
        $this->addTextAreaElement("11_neuroimaging_b_reason", $this->indent . $this->indent . "If no, reason:", array("11_neuroimaging_b{@}=={@}no"), "Required if no MRI at this visit");
        $this->XINRegisterRule("11_neuroimaging_b", array("11_neuroimaging_a{@}!={@}no"), "Required if willing to participate");
        $this->XINRegisterRule("11_neuroimaging_c", array("11_neuroimaging_a{@}!={@}no"), "Required if willing to participate");
        $this->form->addElement("select", "11_neuroimaging_c", $this->indent . "C. Is participant willing to have an MRI at F3?", $this->yesNoNA);
        $this->form->addElement("static", null, $this->indent . $this->indent . "<i>If yes, appointment to be scheduled for F3 MRI</i>");
        $this->form->addElement("static", null, $this->indent . $this->indent . "<i>If NA, skip to question 13.</i>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "11_neuroimaging_d", $this->indent . "D. Has participant given signed consent for the imaging study at F3?", $this->yesNoNA);
        $this->addTextAreaElement("11_neuroimaging_d_reason", $this->indent . $this->indent . "If no, reason:", array("11_neuroimaging_d{@}=={@}no"), "Required if no signed consent for F3");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("header", null, "Olfaction Test");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "13_olfaction_a", "13. A. Is participant doing the olfaction test today?", $this->yesNo); 
        $this->addTextAreaElement("13_olfaction_a_reason", $this->indent . $this->indent . "If no, reason:", array("13_olfaction_a{@}=={@}no"), "Required if you specified 'no'");
        $this->form->addElement("select", "13_olfaction_b", $this->indent . "B. Has participant given signed consent for the olfaction test at enrollment?", $this->yesNo);
        $this->XINRegisterRule("13_olfaction_b", array("13_olfaction_a{@}=={@}yes"), "Required if doing test today");
        $this->addTextAreaElement("13_olfaction_b_reason", $this->indent . $this->indent . "If no, reason:", array("13_olfaction_b{@}=={@}no"), "Required if you specified 'no'");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("header", null, "Lumbar Puncture Study");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "14_LP_a", "14. A. Has participant viewed the LP video at enrollment?", $this->yesNoNA);
        $this->form->addElement("static", null, $this->indent . $this->indent . "<i>If NA, skip to question 15.</i>");
        $this->addTextAreaElement("14_LP_a_no_reason", $this->indent . $this->indent . "If no, reason:", array("14_LP_a{@}=={@}no"), "Required if you specified 'no'");
        $this->form->addElement("select", "14_LP_b", $this->indent . "B. Is participant willing to participate in the lumbar puncture study?", $this->yesNo);
        $this->form->addElement("select", "14_LP_c", $this->indent . "C. Has participant signed consent for the lumbar puncture study at enrollment?", $this->yesNo);
        $this->XINRegisterRule("14_LP_c", array("14_LP_b{@}=={@}yes"), "Required if willing to participate");
        $this->form->addElement("static", null, $this->indent . $this->indent . "<i>If yes, appointment to be scheduled for Lumbar Puncture</i>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("header", null, "Naproxen Trial");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "15_naproxen_a", "15. A. Is participant willing to participate in the naproxen pilot trial?", $this->yesNoNA); 
        $this->form->addElement("static", null, $this->indent . $this->indent . "<i>If NA, skip the remainder of this question.</i>");
        $this->addTextAreaElement("15_naproxen_a_no_reason", $this->indent . $this->indent . "If no, reason:", array("12_naproxen_a{@}=={@}no"), "Required if you specified 'no'");
        $this->form->addElement("select", "15_naproxen_b", $this->indent . "B. Has participant signed consent for the naproxen pilot trial at enrollment?", $this->yesNo);
        $this->XINRegisterRule("15_naproxen_b", array("15_naproxen_a{@}=={@}yes"), "Required if willing to participate");
        $this->form->addElement("static", null, $this->indent . $this->indent . "<i>If yes, appointment to be scheduled for Naproxen Pilot Trial</i>");
        $this->addTextAreaElement("15_naproxen_b_no_reason", $this->indent . $this->indent . "If no, reason:", array("12_naproxen_b{@}=={@}no"), "Required if you specified 'no'");
        $this->form->addElement("static", null, "</br>");
        $this->addTextAreaElement("comments", "Comments:", array("comments{@}=={@}NEVER_REQUIRED"));
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");

        if ($visitLabel == 'POIEP00') {
            $this->XINRegisterRule("4_a_blood_labs", array("4_a_blood_labs{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("4_b_blood_biosamples", array("4_b_blood_biosamples{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("5_a_urinalysis_chemstrip", array("5_a_urinalysis_chemstrip{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("5_b_urinalysis_biosamples", array("5_b_urinalysis_biosamples{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("11_neuroimaging_a", array("11_neuroimaging_a{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("11_neuroimaging_b", array("11_neuroimaging_b{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("11_neuroimaging_c", array("11_neuroimaging_c{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("11_neuroimaging_d", array("11_neuroimaging_d{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("13_olfaction_a", array("13_olfaction_a{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("14_LP_a", array("14_LP_a{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("14_LP_b", array("14_LP_b{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("15_naproxen_a", array("15_naproxen_a{@}=={@}NEVER_REQUIRED"));
        } else {
            $this->XINRegisterRule("6_EKG", array("6_EKG{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("QTcB_interval", array("QTcB_interval{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("bp_systolic_out_of_range", array("bp_systolic_out_of_range{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("bp_diastolic_out_of_range", array("bp_diastolic_out_of_range{@}=={@}NEVER_REQUIRED"));
        }

        $url = "main.php?test_name=".$this->testName."&candID=".$_REQUEST['candID']."&sessionID=".$sessionid."&commentID=".$commentid."&subtest=".$_REQUEST['subtest'];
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

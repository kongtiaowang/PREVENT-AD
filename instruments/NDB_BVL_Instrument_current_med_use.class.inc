<?php

require_once('RequiredIf.inc');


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

	function setup($commentID, $page){
		$this->formType="XIN";
		$this->form = new HTML_Quickform('test_form');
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
		$this->_selectMultipleElements = array("1_pain_relievers", "2_histamine", "3_anticoagulant", "4_corticosteroids", "5_reductase_inhibitors", "6_cardiovascular", "7_hormone_replacement", "8_vitamins", "9_supplements", "10_osteoporosis", "11_thyroid", "12_allergy", "13_diabetes", "14_corticosteroids_inhalator");

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_pain_relievers');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'Examiner'); 
		//$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', "1_pain_relievers", "1_pain_relievers_other", "2_histamine_other", "3_anticoagulant_other", "4_corticosteroids_other", "5_reductase_inhibitors_other", "6_cardiovascular_other_1", "7_hormone_replacement_other", "9_supplement_other_1","10_osteoporosis_other", "11_thyroid_other", "12_allergy_other", "13_diabetes_other", "14_inhalator_other", "15_other_1"); 
		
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
		if(ereg("current_med_use(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement("select", "1_pain_relievers", "1. Is the participant currently taking any non-steroidal anti-inflammatory, pain relieving, or aspirin-containing medications (select all that apply):", array(null=>"", "none"=>"None of the above", "acetaminophen"=>"Acetaminophen (Tylenol)", "acetylsalicylic_acid"=>"Acetylsalicylic Acid (Entrophen, Aspirin)", "celecoxib"=>"Celecoxib (Celebrex)", "ibuprofen"=>"Ibuprofen (Advil, Motrin)", "indomethacin"=>"Indomethacin (Indocid)", "naproxen"=>"Naproxen (Naprosyn, Aleve)", "diclofenac"=>"Diclofenac (Voltaren)", "meloxicam"=>"Meloxicam (Mobicox)", "diclofenac_sodique"=>"Diclofenac sodique - misoprostol (Arthrotec)", "piroxicam"=>"Piroxicam (Felden)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
		$this->addTextAreaElement("1_pain_relievers_other", $this->indent . "Other (specify):", array("1_pain_relievers{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "2_histamine", "2. Is the participant currently taking any histamine H2 receptor antagonist/other gastrointestinal medications (select all that apply)", array(null=>"", "none"=>"None of the above","cimetidine"=>"Cimetidine (Tagamet)", "famotidine"=>"Famotidine (Pepcid)", "lansoprazole"=>"Lansoprazole (Prevacid)", "omeprazole"=>"Omeprazole (Losec)", "ranitidine"=>"Ranitidine (Zantac)", "nexium"=>"Nexium", "patoprazole"=>"Pantoprazole (Pantoloc)", "tums"=>"Tums", "mylanta"=>"Mylanta", "maalox"=>"Maalox", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
		$this->addTextAreaElement("2_histamine_other", $this->indent . "Other (specify):", array("2_histamine{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "3_anticoagulant", "3. Is the participant currently taking any anticoagulant/antiplatelet medications (select all that apply)", array(null=>"", "none"=>"None of the above", "clopidogrel"=>"Clopidogrel (Plavix)", "heparin"=>"Heparin", "warfarin"=>"Warfarin (Coumadin)", "dipyridamole"=>"Dipyridamole (Aggrenox)", "ticlopidine"=>"Ticlopidine (Ticlid)", "dabigatran"=>"Dabigatran etexilate (Pradax)", " acenocoumaral"=>"Acenocoumaral (Sintrom)", "enoxaparin"=>"Enoxaparin (Lovenox)", "dalteparin"=>"Dalteparin (Fragmin)", "rivaroxaban"=>"Rivaroxaban (Xarelto)",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
		$this->addTextAreaElement("3_anticoagulant_other", $this->indent . "Other (specify):", array("3_anticoagulant{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "4_corticosteroids", "4. Is the participant currently taking any systemic corticosteroids (select all that apply)", array(null=>"", "none"=>"None of the above", "betamethasone"=>"Betamethasone sodium (Celestone)", "cortisol"=>"Cortisol", "cortisone"=>"Cortisone", "dexamethasone"=>"Dexamethasone (Decadron)", "hydrocortisone"=>"Hydrocortisone (Hydrocortone)", "methylprednisolene"=>"Methylprednisolone (Solu-medrol)", "prednisone"=>"Prednisone", "prednisolene"=>"Prednisolene (Prelone)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
		$this->addTextAreaElement("4_corticosteroids_other", $this->indent . "Other (specify):", array("4_corticosteroids{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "5_reductase_inhibitors", "5. Is the participant currently taking any HMG-CO A reductase inhibitors (Statins)(select all that apply)", array(null=>"", "none"=>"None of the above", "atorvastatin_calcium"=>"Atorvastatin calcium (Lipitor)", "simvastatin"=>"Simvastatin (Zocor)", "pravastatin_sodium"=>"Pravastatin sodium (Pravachol)", "lovastatin"=>"Lovastatin (Mevacor)", "fluvastatin_sodium"=>"Fluvastatin sodium (Lescol)", "lovastatin2"=>"Lovastatin (Advicor)", "fenofibrate"=>"Fenofibrate (Tricor)", "cholestyramine"=>"Cholestyramine (Questran)", "gemfibrozil"=>"Gemfibrozil (Lopid)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
		$this->addTextAreaElement("5_reductase_inhibitors_other", $this->indent . "Other (specify):", array("5_reductase_inhibitors{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "6_cardiovascular", "6. Is the participant currently taking any cardiovascular/antihypertensive medications (select all that apply)", array(null=>"", "none"=>"None of the above", "amlodipine_besylate"=>"Amlodipine besylate (Norvasc)", "atenol"=>"Atenolol (Tenormin)", "captopril"=>"Captopril (CapotenÂ)", "clonidine"=>"Clonidine (Catapress)", "digoxin"=>"Digoxin (Lanoxin)", "diltiazem"=>"Diltiazem (Cardizem)", "doxazosin"=>"Doxazosin (Cardura)", "enalapril"=>"Enalapril (Vasotec)", "felodipine"=>"Felodipine (Plendil)", "furosemide"=>"Furosemide (Lasix)", "hydrochlorothiazide"=>"Hydrochlorothiazide (Hydrodiuril)", "hydrochlorothiazide_triamterene"=>"Hydrochlorothiazide+triamterene (Diazyde)", "lisinopril"=>"Lisinopril (Prinivil, Zestril)", "lozartan_potassium"=>"Lozartan potassium (Cozaar)", "lozartan_potassium_hydrochlorothiazide"=>"Lozartan potassium with hydrochlorothiazide (Hyzaar)", "metoprolol"=>"Metoprolol (Lopressor)", "nifedipine"=>"Nifedipine (Procardia, Adalat)", "propanolol"=>"Propanolol (Inderal)", "quinapril"=>"Quinapril (Accupril)", "terazosin"=>"Terazosin (Hytrin)", "valsartan"=>"Valsartan (Diovan)", "candesartan"=>"Candesartan (Atacand)", "verapamil"=>"Verapamil (Isoptin)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
		$this->addTextAreaElement("6_cardiovascular_other_1", $this->indent . "Other medication (specify):", array("6_cardiovascular{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "7_hormone_replacement", "7. Is the participant currently taking any oestrogen or hormone replacement therapy or selective oestrogens receptor modulators (select all that apply)", array(null=>"", "none"=>"None of the above", "conjugated_oestrogens"=>"Conjugated oestrogens (Premarin)", "raloxifene"=>"Raloxifene (Evista)", "tamoxifen"=>"Tamoxifen (Tamofen, Nolvadex)", "medroxyprogesteron_acetate"=>"Medroxyprogesteron acetate (Provera)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
		$this->addTextAreaElement("7_hormone_replacement_other", $this->indent . "Other medication (specify):", array("7_hormone_replacement{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "8_vitamins", "8. Is the participant currently taking any vitamins (select all that apply)", array(null=>"", "none"=>"None of the above", "multivitamins"=>"Multivitamins", "vit_b"=>"Vitamin B (any)", "vit_c"=>"Vitamin C", "vit_d"=>"Vitamin D", "vit_e"=>"Vitamin E", "vit_k"=>"Vitamin K", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
//		$this->addTextAreaElement("8_vitamins_other", $this->indent . "Other vitamins (specify):", array("8_vitamins{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "9_supplements", "9. Is the participant currently taking any supplements (select all that apply)", array(null=>"", "none"=>"None of the above", "beta_carotene"=>"Beta-carotene", "calcium"=>"Calcium (any form)", "cod_liver_oil"=>"Cod liver oil", "echinacea"=>"Echinacea", "fish_oil"=>"Fish oil", "flax_seed_oil"=>"Flax seed oil", "garlic"=>"Garlic", "gingko_biloba"=>"Gingko biloba", "glucosamine"=>"Glucosamine (any form)", "iron"=>"Iron", "magnesium"=>"Magnesium", "potassium"=>"Potassium (any form)", "selenium"=>"Selenium", "zinc"=>"Zinc", "coenzyme_q10"=>"Coenzyme Q10", "folic_acid"=>"Folic acid",  "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
		$this->addTextAreaElement("9_supplement_other_1", $this->indent . "Other supplement (specify):", array("9_supplements{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "10_osteoporosis", "10. Is the participant currently taking any osteoporosis medications (select all that apply)",  array(null=>"", "none"=>"None of the above", "alendronate"=>"Alendronate (Fosamax)", "risedronate"=>"Risedronate (Actonel)", "raloxifene"=>"Raloxifene (Evista)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
		$this->addTextAreaElement("10_osteoporosis_other", $this->indent . "Other medication (specify):", array("10_osteoporosis{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "11_thyroid", "11. Is the participant currently taking any thyroid medications (select all that apply)", array(null=>"", "none"=>"None of the above", "levothyroxine_sodium"=>"Levothyroxine sodium (Synthroid)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
		$this->addTextAreaElement("11_thyroid_other", $this->indent . "Other medication (specify):", array("11_thyroid{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "12_allergy", "12. Is the participant currently taking any allergy medications (select all that apply)", array(null=>"", "none"=>"None of the above", "diphen_hydramine"=>"Diphen Hydramine (Benadryl)", "loratidine"=>"Loratidine (Claritin)", "fexofenadine"=>"Fexofenadine (Allegra)", "fluticasone_propionate"=>"Fluticasone propionate (Flonase)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
		$this->addTextAreaElement("12_allergy_other", $this->indent . "Other medication (specify):", array("12_allergy{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "13_diabetes", "13. Is the participant currently taking any medications for diabetes (select all that apply)", array(null=>"", "none"=>"None of the above", "glucophage"=>"Glucophage", "glyburide"=>"Glyburide (Diabeta)", "insulin"=>"Insulin", "gliclazide"=>"Gliclazide (Diamicron)", "repaglinide"=>"Repaglinide (GlucoNorm)", "acarbose"=>"Acarbose (Prandase)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '8'");
		$this->addTextAreaElement("13_diabetes_other", $this->indent . "Other medication (specify):", array("13_diabetes{@}=={@}other"), "This field is required if you specified 'other'");
		$this->form->addElement("select", "14_corticosteroids_inhalator", "14. Is the participant currently taking any corticosteroids inhalator (select all that apply)", array(null=>"", "none"=>"None of the above", "fluticasone"=>"Fluticasone (Flovent, Flovent Rotadisk)", "budesonide"=>"Budesonide (Pulmicort, Pulmicort turbuhaler, Symbicort)", "beclomethasone"=>"Beclomethasone (Beclovent, Becloforte, Vanceril)", "triamcinolone"=>"Triamcinolone (Azmacort)", "beclomethasone_dipropionate"=>"Beclomethasone Dipropionate (QVAR)", "mometasone_fuorate"=>"Mometasone Fuorate / Formoterol Fumarate Dihydrate (Zenhale)", "fluticasone_propionate"=>"Fluticasone Propionate  (Advair)", "ciclesonide"=>"Ciclesonide (Omnaris)", "beclomethasone"=>"Beclomethasone (Beconase) (nasal)", "fusidic_acid"=>"Fusidic acid (Fucidin) (cream)", "hydrocortisone_acetate"=>"Hydrocortisone acetate (Uremol HC, HemCort, Anusol)", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
		$this->addTextAreaElement("14_inhalator_other", $this->indent . "Other inhalator (specify):", array("14_corticosteroids_inhalator{@}=={@}other"), "This field is required if you specified 'other'");
		$this->addTextAreaElement("15_other_1", "15. Is the participant is taking any other medications/supplements (specify):", array("15_other_1{@}=={@}NEVER_REQUIRED"));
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

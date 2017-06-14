<?php

require_once('RequiredIf.inc');


class NDB_BVL_Instrument_inclusion_exclusion extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
    var $yesNoNA = array(null=>"", "yes"=>"Yes", "no"=>"No", "N/A"=>"N/A","not_answered"=>"Not Answered");
    var $yesNoDecisionpostpone = array(null=>"", "yes"=>"Yes", "no"=>"No", "decision_postpone"=>"Decision Postpone", "not_answered"=>"Not Answered");

/*
	var $education_choices = array(null => "", "not_answered" => "Not Answered", "j_high" => "Junior High", "some_hs" => "Some Highschool", "some_college_12yr_degree" => "Some College 12yr Degree", "college_degree" => "College Degree", "some_grad_level" => "Some Graduate Level", "grad_degree" => "Graduate Degree");
*/	
	/*
	INSERT INTO test_names VALUES ('', 'inclusion_exclusion', 'Telephone Screening Interview', '0', '1');

	INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'inclusion_exclusion_page1', 'Exclusionary Factors', 1);
	INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'inclusion_exclusion_page2', 'Medical History or MRI/Sedation', 2);
	INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'inclusion_exclusion_page3', 'Medical Records / Research Staff', 3);

	INSERT INTO test_battery VALUES ('', 'inclusion_exclusion', '150', '210', 'Y', 'Screening', '1');
	INSERT INTO test_battery VALUES ('', 'inclusion_exclusion', '300', '420', 'Y', 'Screening', '2');
	INSERT INTO test_battery VALUES ('', 'inclusion_exclusion', '150', '420', 'Y', 'Screening', '3');
	
	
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
		$this->form = new LorisForm('test_form');
		$this->page = $page;            // page label (number or
		// string - used by
		// user-defined child classes)

		// set the object properties
		$this->testName = "inclusion_exclusion";           // test_names.Test_name
		$this->table = 'inclusion_exclusion';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken", "eligibility_date");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_age');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'UserID', 'Testdate', 'Window_Difference', 'Candidate_Age', 'comments'); 
		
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
		if(preg_match("/inclusion_exclusion(_page[0-9]+)/",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Inclusion - Exclusion Criteria");
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
		// automatically adds examiner & date of administration
		$this->_addMetadataFields();

        	$this->form->addElement("static", null, "</br>");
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
		
        
		
	  // $this->addDateElement('candidate_dob', "Date of Birth:");
       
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

		$this->form->addElement('header', 'instrument_title', "Inclusion - Exclusion Criteria");
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>Inclusion Criteria</b>");

		$this->form->addElement('static', null, "1. Is the participant:");
		$this->form->addElement('static', null, $this->indent . "60 years and older, or");
		$this->form->addElement("select", "1_age", $this->indent . "55 and older if current age is within 15 years of affected relative's est. age of onset of AD dementia?", $this->yesNo);
//		$this->form->addElement("select", "1_age", "1. Is the participant 60 years and older?", $this->yesNo);
		$this->form->addElement("select", "2_education", "2. Does the participant have 6 years of formal education or more?", $this->yesNo);
		$this->form->addElement("select", "3_language", "3. Can the participant read or write French or English fluently enough to participate in written testing?", $this->yesNo);
                $db =& Database::singleton();
                $visitLabel = $db->pselectOne("SELECT Visit_label from session where ID =:id", array('id'=>$_REQUEST['sessionID']));
                if ($visitLabel == 'POIEP00') {
		     $this->form->addElement("select", "4_alzheimer_family_history", "4. Family history of a parent or multiple siblings who developed Alzheimer-like dementia,", $this->yesNo);
		     $this->form->addElement("select", "5_collateral_respondent", "5. Does the participant have a collateral respondent who is available to provide information on the cognitive and health status of the participant and someone to come for Lumbar Puncture procedure?", $this->yesNo);
                } else {
                     $this->form->addElement("select", "4_alzheimer_family_history", "4. Does the participant have a positive family of Alzheimer-like dementia?", $this->yesNo);
		     $this->form->addElement("select", "5_collateral_respondent", "5. Does the participant have a collateral respondent who is available to provide information on the cognitive and health status of the participant and willing to come to each follow-up visit?", $this->yesNo); 
                }
		$this->form->addElement("select", "genetic_testing", "Has the participant given prior informed consent to undergo genetic testing for APOE and other known or suspected genetic risk factors?", $this->yesNo);
                if ($visitLabel == 'POIEP00') {
                     $this->form->addElement("select", "6_blood_urine", "6. Is the participant willing to undergo blood test and urine donation?", $this->yesNo);
                } else {
                     $this->form->addElement("select", "6_blood_urine", "6. Is the participant willing to undergo blood test and urine donation annually?", $this->yesNo); 
                }
		$this->form->addElement("select", "lp_csf_collection", "Is the participant willing to undergo four lumbar punctures for collection of CSF?", $this->yesNo);
		$this->form->addElement("select", "mri_fmri_scans", "Is the participant capable and willing to undergo two MRI/ fMRI scans?", $this->yesNo);

		$this->form->addElement("select", "7_sub_studies", "7. Is the participant willing to consider participation in one or more sub-studies?", $this->yesNo); 
		$this->form->addElement("select", "8_limit_med_use", "8. Is the participant willing to limit the use of a number of different over-the-counter or prescription medicines (if possible)?", $this->yesNo); 
		$this->form->addElement("select", "9_regular_visits", "9. Is the participant willing to participate in regular visits?", $this->yesNo);
                $this->form->addElement("select", "limit_med_prolong_QTc", "Is the participant willing to limit use of number of different over-the-counter or prescription medicines (e.g., tricyclic antidepressants, anti-histamines, etc) known to prolong QTc interval?", $this->yesNo);
                $this->form->addElement("select", "remain_lipid_lowering", "Is the participant willing to remain on a stable dose of statin or other lipid lowering drug, during the trial period, if, in the opinion of study physician these medications can safely be co-administered with probucol?", $this->yesNoNA);
                if ($visitLabel == 'POIEP00') {
                     $this->form->addElement("select", "10_consent", "Is the participant willing to sign the consent form for all specified procedures?", $this->yesNo);
                } else {
		     $this->form->addElement("select", "10_consent", "10. Is the participant willing to sign a consent form?", $this->yesNo);
                }

                if ($visitLabel != 'POIEP00') {
                     $this->XINRegisterRule("genetic_testing", array("genetic_testing{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("lp_csf_collection", array("lp_csf_collection{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("mri_fmri_scans", array("mri_fmri_scans{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("limit_med_prolong_QTc", array("limit_med_prolong_QTc{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("remain_lipid_lowering", array("remain_lipid_lowering{@}=={@}NEVER_REQUIRED"));
                } elseif ($visitLabel == 'POIEP00') {
                     $this->XINRegisterRule("7_sub_studies", array("7_sub_studies{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("8_limit_med_use", array("8_limit_med_use{@}=={@}NEVER_REQUIRED"));
                }

		$this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", null, $this->indent . "<b>If answers to all of the above are yes, continue with exclusion criteria.</b>");
		$this->form->addElement("static", null, $this->indent . "<b>If not, not eligible.");
		$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>Exclusion Criteria</b>");

		
                if ($visitLabel == 'POIEP00') {
		    $this->form->addElement("select", "11_memory_disorder", "Has the participant been diagnosed for memory disorder (including ADHD) previously by a physician, psychologist, nurse-clinician, or other health care provider, or by StoP-AD staff ?", $this->yesNo);
                } else {
		    $this->form->addElement("select", "11_memory_disorder", "11. Is the participant known to have or been diagnosed for memory disorder by a health care provider or PREVENT-AD staff?", $this->yesNo);
                }
		$this->form->addElement("select", "12_memory_medication", "12. Is the participant using available medication for his/her memory (such as memantine, donepezil, rivastigmine or galantamine?)", $this->yesNo); 
		$this->form->addElement("select", "13_cognitive_enhansers", "13. Is the participant taking ginkgo biloba, DHA or other OTC cognitive enhancer 4 doses per week or more?", $this->yesNo); 
		$this->form->addElement("select", "14_vitamin_e", "14. Is the participant using vitamine E at greater than 600 i.u. per day?", $this->yesNo);  
		$this->form->addElement("select", "15_ulcer_complications", "15. Does the participant have any history of peptic ulcer disease complicated by perforation, hemorrhage, or obstruction?", $this->yesNo); 
		$this->form->addElement("select", "16_uncomplicated_ulcer", "16. Does the participant have history of uncomplicated peptic ulcer disease with symptoms in the last 28 days?", $this->yesNo); 
                $this->form->addElement("select", "heart_history", "Does the participant have history of heart disease, myocardial infarction or documented acute coronary syndrome, or arrhythmia (including atrial fibrillation)", $this->yesNo);
                $this->form->addElement("select", "corrected_QT_interval", "Does the participant have corrected QT interval using Bazett's formula (QTcB) interval > 450 msec for males or 470 msec for females, as revealed by EKG and confirmed by reviewing cardiologies", $this->yesNo);
                if ($visitLabel != 'POIEP00') {
                     $this->XINRegisterRule("heart_history", array("heart_history{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("corrected_QT_interval", array("corrected_QT_interval{@}=={@}NEVER_REQUIRED"));
                } elseif ($visitLabel == 'POIEP00') {
                     $this->XINRegisterRule("13_cognitive_enhansers", array("13_cognitive_enhansers{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("14_vitamin_e", array("14_vitamin_e{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("15_ulcer_complications", array("15_ulcer_complications{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("16_uncomplicated_ulcer", array("16_uncomplicated_ulcer{@}=={@}NEVER_REQUIRED"));
                }
		$this->form->addElement("select", "17_clinically_significant_condition", "17. Does the participant have a clinically significant hypertension, anemia, liver disease, or kidney disease in opinion of a study physician?", $this->yesNo); 
                if ($visitLabel == 'POIEP00') {
                     $this->form->addElement("static", null, $this->indent . "[Probucol]Note: participants with treated hypertension who are normotensive as a result of an intervention may be enrolled");
                }
                $this->form->addElement("select", "concurrent_med_prolong", "Does the particant use concurrent OTC or prescription medicines (e.g., tricyclic antidepressants, anti-histamines) known to prolong QTc interval, or to potentiate the tendency of probucol to prolong this interval, in the opinion of a study physician", $this->yesNo);
		$this->form->addElement("select", "18_corticosteroids", "18. Does the participant regularly use systemic or inhalation corticosteroids 4 or more times a week?", $this->yesNo); 
		$this->form->addElement("select", "19_anticoagulant", "19. Does the participant use warfarine, ticlopidine, clopidrogel, or similar anticoagulant?", $this->yesNo); 
		$this->form->addElement("select", "20_allergies", "20. Does the participant have any history of hypersensitivity or allergic response to sulphonamide antibiotics like Bactrim, Septra or to aspirin or other NSAIDs like ibuprofen, diclofenac, naproxen, celecoxib or to probucol, imipramine or trimipramine?", $this->yesNo); 
		$this->form->addElement("select", "21_pain_opiates", "21. Does the participant suffer from any inflammatory or chronic pain condition that necessitates regular use of opiates like oxycodone, hydrocodone, tramadol, meperidine, hydromorphone, NSAIDs or aspirin (>325 mg per day)?", $this->yesNo); 
		$this->form->addElement("select", "22_insulin", "22. Is the participant taking insulin or a modified prepared dietary formulation?", $this->yesNo); 

                //wow what the english
                $this->form->addElement("select", "adhd_diagnosis", "Does the participant has been diagnosed by an health care provider with ADHD (attention deficit hyperactivity disorder) and currently treated?", $this->yesNo); 

		$this->form->addElement("select", "23_trial_interference", "23. Is the participant in another trial that interferes with PREVENT-AD or any of its derivative protocols?", $this->yesNo); 
		$this->form->addElement("select", "24_plasma_creatinine", "24. Is current plasma Creatinine> 1.5 mg/dl (132 mmol/l)?", $this->yesNo); 
		$this->form->addElement("select", "25_substance_dependence", "25. Is the participant on current alcohol, barbiturate or benzodiazepine use or dependence (in the opinion of the study physician)?", $this->yesNo); 
		$this->form->addElement("select", "26_other_condition_drug", "26. Is there any other medical condition that, in the opinion of the study physician, makes it inadvisable for the participant to be assigned a regular dosage of probucol or another drug chosen to be administered as an apoE inducer?", $this->yesNo); 
		$this->form->addElement("select", "27_other_condition_intra_nasal", "27. Is there any other medical condition, that in the opinion of the study physician, makes it inadvisable for the participant to be assigned regular insufflations of intra-nasal insulin?", $this->yesNo); 
		$this->form->addElement("select", "28_other_condition", "28. Is there any other condition that, in the opinion of the study physician, makes it medically inappropriate for the participant to enrol in the program?", $this->yesNo);  

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", null, $this->indent . "<b>All exclusion criteria should be answered 'no'.");
		$this->form->addElement("static", null, $this->indent . "<b>If not, not eligible.");
		$this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "29_eligibility", "29. After revision of lab results, neuropsychological evaluation, and physical examination, does the participant meet all eligibility criteria for admisssion to the PREVENT-AD COHORT?", $this->yesNo); 
		$this->addDateElement("eligibility_date", $this->indent . "<b>If yes</b>, date of eligibility:", $this->dateOptions);
		$this->XINRegisterRule("eligibility_date_date", array("29_eligibility{@}=={@}yes", "eligibility_date_date_status{@}=={@}"), "Date or Not Answered required if specified 'yes'", "eligibility_date_date_group");
		$this->XINRegisterRule("eligibility_date_date_status", array("29_eligibility{@}=={@}yes", "eligibility_date_date{@}=={@}"), "Date or Not Answered required if specified 'yes'", "eligibility_date_date_group");
		$this->form->addElement("select", "enroll_agreement", $this->indent . $this->indent . "Does participant agree to enroll?", $this->yesNo);
		$this->XINRegisterRule("enroll_agreement",  array("29_eligibility{@}=={@}yes"), "Required if specified 'yes'"); 

                $this->form->addElement("static", null, "</br>");
                $this->form->addElement("select", "eligibility_probucol", "After the revision of all laboratory results, data questionnaires and cognitive evaluations, is this participant meeting all criteria for eligibility in PROBUCOL - TRIAL 1?", $this->yesNoDecisionpostpone);
                $this->addTextAreaElement("eligibility_probucol_comments", "Comments:", array('eligibility_probucol_comments{@}=={@}NEVER_REQUIRED'));
                $this->addDateElement("eligibility_probucol_date", $this->indent . "<b>If yes</b>, date of eligibility:", $this->dateOptions);
		$this->XINRegisterRule("eligibility_probucol_date_date", array("eligibility_probucol{@}=={@}yes", "eligibility_probucol_date_date_status{@}=={@}"), "Date or Not Answered required if specified 'yes'", "eligibility_probucol_date_date_group");
		$this->XINRegisterRule("eligibility_probucol_date_date_status", array("eligibility_probucol{@}=={@}yes", "eligibility_probucol_date_date{@}=={@}"), "Date or Not Answered required if specified 'yes'", "eligibility_probucol_date_date_group");
		$this->form->addElement("select", "enroll_agreement_probucol", $this->indent . $this->indent . "Does participant agree to enroll?", $this->yesNo);
		$this->XINRegisterRule("enroll_agreement_probucol",  array("eligibility_probucol{@}=={@}yes"), "Required if specified 'yes'");
                $this->form->addElement("select", "eligibility_probucol_postpone_final", "IF POSTPONE: FINAL DECISION IS:", $this->yesNo);
                $this->XINRegisterRule("eligibility_probucol_postpone_final",  array("eligibility_probucol{@}=={@}decision_postpone"), "Required if specified 'Decision Postpone'"); 

                if ($visitLabel != 'POIEP00') {
                     $this->XINRegisterRule("concurrent_med_prolong", array("concurrent_med_prolong{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("eligibility_probucol", array("eligibility_probucol{@}=={@}NEVER_REQUIRED"));
                } elseif ($visitLabel == 'POIEP00') {
                     $this->XINRegisterRule("20_allergies", array("20_allergies{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("22_insulin", array("22_insulin{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("26_other_condition_drug", array("26_other_condition_drug{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("27_other_condition_intra_nasal", array("27_other_condition_intra_nasal{@}=={@}NEVER_REQUIRED"));
                     $this->XINRegisterRule("29_eligibility", array("29_eligibility{@}=={@}NEVER_REQUIRED"));
                }


                $this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", null, "Please record DNA destruction data within the Participant Status module."); 
	    $this->addTextAreaElement("comments", "30. Comments:", array('comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement("static", null, "</br>");

                $db =& Database::singleton();
                $dateTaken = $db->pselectOne("SELECT Date_taken FROM inclusion_exclusion WHERE CommentID=:cid", array("cid"=>$this->commentID));
                if ($dateTaken > '2015-12-31') {
                    $this->XINRegisterRule("15_ulcer_complications", array("15_ulcer_complications{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("16_uncomplicated_ulcer", array("16_uncomplicated_ulcer{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("20_allergies", array("20_allergies{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("22_insulin", array("22_insulin{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("26_other_condition_drug", array("26_other_condition_drug{@}=={@}NEVER_REQUIRED"));
                    $this->XINRegisterRule("27_other_condition_intra_nasal", array("27_other_condition_intra_nasal{@}=={@}NEVER_REQUIRED"));

                } elseif ($dateTaken < '2015-12-31') {
                    $this->XINRegisterRule("adhd_diagnosis", array("adhd_diagnosis{@}=={@}NEVER_REQUIRED"));
                }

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

<?php

require_once('RequiredIf.inc');


class NDB_BVL_Instrument_general_information extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;


    var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
    /*
       var $education_choices = array(null => "", "not_answered" => "Not Answered", "j_high" => "Junior High", "some_hs" => "Some Highschool", "some_college_12yr_degree" => "Some College 12yr Degree", "college_degree" => "College Degree", "some_grad_level" => "Some Graduate Level", "grad_degree" => "Graduate Degree");
     */	
    /*
       INSERT INTO test_names VALUES ('', 'inclusion_exclusion', 'Demographics', '0', '1');

       INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'general_information_page1', 'Exclusionary Factors', 1);
       INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'general_information_page2', 'Medical History or MRI/Sedation', 2);

       INSERT INTO test_battery VALUES ('', 'inclusion_exclusion', '150', '210', 'Y', 'Screening', '1');
       INSERT INTO test_battery VALUES ('', 'inclusion_exclusion', '300', '420', 'Y', 'Screening', '2');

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
        $this->testName = "general_information";           // test_names.Test_name
        $this->table = 'general_information';              // name of database table corresponding to instrument
        // data keyed by commentID
        $this->commentID = $commentID;

        //The array of dates/timestamps to convert to database dates/timestamps
        //Any HTML_Quickform date elements must be listed here
        $this->dateTimeFields=array("Date_taken");

        //The array of selects with multiple answers allowed
        //Any HTML_Quickform multiple selects must be listed here
        $this->_selectMultipleElements = array("7_language", "10b_other_family_dementia_history");

        // required fields for data entry completion status
        $this->_requiredElements = array('Examiner', '1_age', '11_appetite_habits');
        $this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate'); 
        //$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', "ethnicity_other", "5_work", "6_retired", "residence_other", "family_member_death_cause_1", "family_member_death_cause_2", "family_member_death_cause_3", "family_member_death_cause_4", "family_member_death_cause_5", "other_family", "other_preventad_family_specify", "abnormal_appetite", "abnormal_sleeping", "cigarette_stopped", "cigarette_yes", "cigar_stopped", "cigar_yes", "pipe_stopped", "pipe_yes", "drug_stopped", "drug_yes", "alcohol_stopped", "alcohol_yes", "21_hobbies", "22_activity_1", "22_activity_2", "22_activity_3", "22_activity_4", "22_activity_5", "22_activity_6", "23_memory_test_reason", "23_memory_test_results", "24_brain_scan_reason", "24_brain_scan_results", "allergies_1");  

        $this->localDefaults = array_merge($this->localDefaults, array("family_member_header"=>"Family member:", "age_death_header"=>"Age at death:", "age_onset_header"=>"Age of onset (appr. if known):"));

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
        if(ereg("general_information(_page[0-9]+)",$this->page,$matches)){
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
        $this->form->addElement('header', 'instrument_title', "General Information");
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

        $ages = array_combine(range(30, 110), range(30, 110));
        $ages = array(null=>'') + $ages + array("not_answered"=>"Not Answered");
        $education = array_combine(range(0, 30), range(0, 30));
        $education = array(null=>'') + $education + array("not_answered"=>"Not Answered");

        $this->form->addElement("header", null, "Personal Data");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "1_age", "1. Age:", $ages);
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, $this->indent . "<b>If not 60 or over, not eligible for the moment. Stop.");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "2_ethnicity", "2. Ethnicity:", array(null=>"", "caucasian"=>"Caucasian", "hispanic"=>"Hispanic", "african_american"=>"African-American", "asian"=>"Asian", "other"=>"Other", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("2_ethnicity", array("1_age{@}>={@}60"), "This field is required");
        $this->addTextAreaElement("ethnicity_other", $this->indent . "Other ethnicity:", array("2_ethnicity{@}=={@}other"), "Required if you specified 'other'");
        $this->form->addElement("select", "3_marital_stat", "3. Marital Status:", array(null=>"", "single"=>"Single", "married"=>"Married", "common_law"=>"Common law", "separated"=>"Separated", "divorced"=>"Divorced", "widowed"=>"Widowed", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("3_marital_stat", array("1_age{@}>={@}60"), "This field is required");
        $this->form->addElement("select", "4_education", "4. Total number of years of formal education:", $education);
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, $this->indent . "<b>If less than 6 years, not eligible. Stop.");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "level_of_education", $this->indent . "Level of education", array(null=>"", "some_elementary"=>"Some Elementary", "elementary"=>"Elementary", "some_highschool"=>"Some High School", "highschool"=>"High School", "some_collegeclassic"=>"Some College/Classic", "collegeclassic"=>"College/Classic", "some_undergraduate"=>"Some Undergraduate", "undergraduate"=>"Undergraduate", "some_postgraduate"=>"Some Post Graduate", "postgraduate"=>"Post Graduate", "not_answered"=>"Not Answered"));
        $this->form->addElement("static", null, "</br>");


        $this->addTextAreaElement("5_work", "5. What kind of work/profession do you have/have you had?", array("4_education{@}>={@}6"), "This field is required");
        $this->addTextAreaElement("6_retired", "6. If you are retired, when did you retire?", array("4_education{@}>={@}6"), "This field is required");
        $this->form->addElement('select', "7_language", "7. Language fluenly spoken and written (select 1 or more):", array(null=>"", "english"=>"English", "french"=>"French", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'"); 
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, $this->indent . "<b>If none, not eligible. Stop.");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "8_residence", "8. Do you live in a(n):", array(null=>"", "house"=>"House", "condo"=>"Condo", "private_residence"=>"Private residence", "apartment"=>"Apartment", "other"=>"Other", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("8_residence", array("7_language{@}=={@}english|french"), "This field is required");
        $this->addTextAreaElement("residence_other", $this->indent . "Other residence:", array("8_residence{@}=={@}other"), "Required if you specified 'other'"); 
        $this->form->addElement("select", "9_living_situation", "9. Do you live with:", array(null=>"", "spouse"=>"Spouse", "alone"=>"Alone", "spouse_kids"=>"Spouse and kid(s)", "kids"=>"Kid(s)", "other"=>"Other", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("9_living_situation", array("7_language{@}!={@}other"), "This field is required");
        $this->addTextAreaElement("living_situation_other", $this->indent . "Other living situation:", array("9_living_situation{@}=={@}other"), "Required if you specified 'other'");
        $this->form->addElement("select", "10_family_history_alzheimer", "10. Family history of first-degree relative(s) with Alzheimer-like dementia:", $this->yesNo);
        $this->XINRegisterRule("10_family_history_alzheimer", array("7_language{@}!={@}other"), "This field is required");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, $this->indent . "<b>If no, not eligible. Stop.");
        $this->form->addElement("static", null, "</br>");

        $agesNA = array_combine(range(30, 110), range(30, 110));
        $agesNA = array(null=>"", "not_applicable"=>"N/A") + $agesNA + array("not_answered"=>"Not Answered");

        for ($i = 1; $i<8; $i++)
        {
            /*			$this->form->addElement("select", "family_member_{$i}", $this->indent . "Family member $i:", array(NULL=>"", "mother"=>"Mother", "father"=>"Father", "sibling"=>"Sibling", "not_answered"=>"Not Answered"));
                        if ($i == 1)
                        $this->XINRegisterRule("family_member_{$i}", array("10_family_history_alzheimer{@}=={@}yes"), "Required if specified 'yes'");
                        else	
                        $this->XINRegisterRule("family_member_{$i}", array("family_member_{$i}{@}=={@}NEVER_REQUIRED"));
             */		$group[] =&$this->form->createElement("static", "family_member_header", null);
            $group[] =&$this->form->createElement("static", "age_death_header", null);
            $group[] =&$this->form->createElement("static", "age_onset_header", null);
            $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
            unset($group);



            $group[] = &$this->form->createElement("select", "family_member_{$i}", null, array(NULL=>"", "mother"=>"Mother", "father"=>"Father", "sibling"=>"Sibling", "not_answered"=>"Not Answered"));
            $group[] = &$this->form->createElement("select", "family_member_death_age_{$i}", null, $agesNA);
            $group[] = &$this->form->createElement('select', "family_member_age_onset_{$i}", null, $agesNA);
            $this->form->addGroup($group, "family_member_death_{$i}", null, $this->_GUIDelimiter, false);
            unset($group);

            if ($i == 1)
                $this->XINRegisterRule("family_member_{$i}", array("10_family_history_alzheimer{@}=={@}yes"), "Required if specified 'yes'", "family_member_{$i}");
            else
                $this->XINRegisterRule("family_member_{$i}", array("family_member_{$i}{@}=={@}NEVER_REQUIRED"), "family_member_{$i}");
            $this->XINRegisterRule("family_member_death_age_{$i}", array("family_member_{$i}{@}!={@}"), "Age required if you specified a family member", "family_member_death_{$i}");
            $this->XINRegisterRule("family_member_age_onset_{$i}", array("family_member_{$i}{@}!={@}"), "Age required if you specified a family member", "family_member_death_{$i}");

            $this->XINRegisterRule("family_member_death_age_{$i}", array("family_member_{$i}{@}!={@}"), "Age required if you specified a family member", "family_member_death_{$i}");
            $this->XINRegisterRule("family_member_age_onset_{$i}", array("family_member_{$i}{@}!={@}"), "Age required if you specified a family member", "family_member_death_{$i}");

            $this->form->addElement("static", null, "</br>");
            $this->form->addElement("static", null, "</br>");
        }

        $this->form->addElement("select", "10a_number_siblings", "10a. Number of siblings including participant:", array(null=>"", "1"=>"1", "2"=>"2", "3"=>"3", "4"=>"4", "5"=>"5", "6"=>"6", "7"=>"7", "8"=>"8", "9", "9", "10"=>"10", "11"=>"11", "12"=>"12", "13"=>"13", "14"=>"14", "15"=>"15", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "10b_other_family_dementia_history", "10b. Do any other family members have a history of memory problems? Select all that apply:", array(null=>"", "no"=>"No", "aunt"=>"Aunt", "uncle"=>"Uncle", "grandparents"=>"Grandparents", "cousin"=>"Cousin", "other"=>"Other", "not_answered"=>"Not Answered"), "multiple size = '5'");
        $this->XINRegisterRule("10b_other_family_dementia_history", array("10_family_history_alzheimer{@}!={@}no"), "Required if had family history of Alzheimer-like dementia");
        $this->addTextAreaElement("other_family", $this->indent . $this->indent . "If 'other', specify:", array("10b_other_family_dementia_history{@}=={@}other"), "Required if you specified 'other'"); 
        $this->form->addElement("select", "other_preventad_family", $this->indent . "Do you have a family member who is also a participant in this Prevent-AD study?", $this->yesNo);
        $this->addTextAreaElement("other_preventad_family_specify", $this->indent . $this->indent . "If 'yes', specify Candidate ID:", array("other_preventad_family{@}=={@}yes"), "Required if you specified 'yes'"); 
        $this->form->addElement("static", null, "</br>");

    }

    function _page2() {


        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("header", null, "Life Style");
        $this->form->addElement("static", null, "</br>");


        $normalAbnormal = array(NULL=>"", "normal"=>"Normal", "abnormal"=>"Abnormal", "not_answered"=>"Not Answered");
        $substanceConsumption = array(NULL=>"", "never"=>"Never", "stopped"=>"Stopped", "yes"=>"Yes", "not_answered"=>"Not Answered");

        $this->form->addElement("select", "11_appetite_habits", "11. Appetite habits:", $normalAbnormal); 
        $this->addTextAreaElement("abnormal_appetite", $this->indent . "If abnormal, please specify:", array("11_appetite_habits{@}=={@}abnormal"), "Required if you specified 'abnormal'");

        $this->form->addElement("select", "12_sleeping_habits", "12. Sleeping habits:", $normalAbnormal);
        $this->addTextAreaElement("abnormal_sleeping", $this->indent . "If abnormal, please specify:", array("12_sleeping_habits{@}=={@}abnormal"), "Required if you specified 'abnormal'"); 
        $this->form->addElement("select", "13_cigarette_smoking", "13. Cigarette smoking:", $substanceConsumption); 
        $this->addTextAreaElement("cigarette_stopped", $this->indent . "If stopped, when?", array("13_cigarette_smoking{@}=={@}stopped"), "Required if selected 'stopped'"); 
        $this->addTextAreaElement("cigarette_yes", $this->indent . "If yes, please specify quantity:", array("13_cigarette_smoking{@}=={@}yes"), "Required if selected 'yes'"); 
        $this->form->addElement("select", "14_cigar_smoking", "14. Cigar smoking:", $substanceConsumption); 
        $this->addTextAreaElement("cigar_stopped", $this->indent . "If stopped, when?", array("14_cigar_smoking{@}=={@}stopped"), "Required if selected 'stopped'"); 
        $this->addTextAreaElement("cigar_yes", $this->indent . "If yes, please specify quantity:", array("14_cigar_smoking{@}=={@}yes"), "Required if selected 'yes'"); 
        $this->form->addElement("select", "15_pipe_smoking", "15. Pipe smoking:", $substanceConsumption); 
        $this->addTextAreaElement("pipe_stopped", $this->indent . "If stopped, when?", array("15_pipe_smoking{@}=={@}stopped"), "Required if selected 'stopped'"); 
        $this->addTextAreaElement("pipe_yes", $this->indent . "If yes, please specify quantity:", array("15_pipe_smoking{@}=={@}yes"), "Required if selected 'yes'"); 
        $this->form->addElement("select", "16_drug_consumption", "16. Drug consumption", $substanceConsumption); 
        $this->addTextAreaElement("drug_stopped", $this->indent . "If stopped, when?", array("16_drug_consumption{@}=={@}stopped"), "Required if selected 'stopped'"); 
        $this->addTextAreaElement("drug_yes", $this->indent . "If yes, please specify quantity:", array("16_drug_consumption{@}=={@}yes"), "Required if selected 'yes'"); 
        $this->form->addElement("select", "17_alcohol_consumption", "17. Alcohol consumption", $substanceConsumption); 
        $this->addTextAreaElement("alcohol_stopped", $this->indent . "If stopped, when?", array("17_alcohol_consumption{@}=={@}stopped"), "Required if selected 'stopped'"); 
        $this->addTextAreaElement("alcohol_yes", $this->indent . "If yes, please specify quantity:", array("17_alcohol_consumption{@}=={@}yes"), "Required if selected 'yes'"); 
        $this->form->addElement("select", "18_dependency", "18. In the opinion of study physician is there any abuse or dependence?", $this->yesNo); 

        $this->form->addElement("select", "19_glasses_contacts", "19. Wear glasses/contact lenses?", $this->yesNo); 
        $this->form->addElement("select", "20_dentures", "20. Wear dentures?", $this->yesNo); 
        $this->form->addElement("select", "dentures_types", $this->indent . "If yes, please specify:", array(NULL=>"", "upper"=>"Upper", "lower"=>"Lower", "both"=>"Upper and Lower", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("dentures_types", array("20_dentures{@}=={@}yes"), "Required if you specified 'yes'"); 
        $this->addTextAreaElement("21_hobbies", "21. Description of hobbies:"); 

	$this->addTextAreaElement("22_description", "22. Description of physical activities:");
	$activityLevels = array(NULL=>"", "light_intensity"=>"Light intensity", "reg_light_intensity"=>"Regular Light intensity", "reg_mod_intensity"=>"Regular Moderate intensity", "reg_high_intensity"=>"Regular High intensity", "not_answered"=>"Not Answered");
        $this->form->addElement("select", "22_activity_level", $this->indent . "Physical activity level:", $activityLevels);
//        $this->form->addElement("static","22_activity_1", $this->indent . "Physical activity 1 and hours/week:");
        //	$this->addNumericElement("22_activity_1_hours", $this->indent . "Hours per week:"); 
//        $this->form->addElement("static","22_activity_2", $this->indent . "Physical activity 2 and hours/week:");
//	$this->form->addElement("static","22_activity_3", $this->indent . "Physical activity 3 and hours/week:");
//        $this->form->addElement("static","22_activity_4", $this->indent . "Physical activity 4 and hours/week:");
//        $this->form->addElement("static","22_activity_5", $this->indent . "Physical activity 5 and hours/week:");
//        $this->form->addElement("static","22_activity_6", $this->indent . "Physical activity 6 and hours/week:");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("header", null, "History of memory tests and brain scans");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "23_memory_tests", "23. Has the participant ever been given memory tests by his/her doctor or another healthcare professional?", $this->yesNo);
        $this->form->addElement("static", null, $this->indent . "If yes:");

        $age = array_combine(range(0, 85), range(0, 85));
        $age = array(null=>'') + $age + array("not_answered"=>"Not Answered");
        $brain_scan_age = array_combine(range(0, 85), range(0, 85));
        $brain_scan_age = array(null=>'') + $brain_scan_age + array("not_answered"=>"Not Answered");

        $this->form->addElement("select", "23_memory_test_age", $this->indent . "a. At what age?", $age);
        $this->XINRegisterRule("23_memory_test_age", array("23_memory_tests{@}=={@}yes"), "Required if you specified 'yes'");
        $this->addTextAreaElement("23_memory_test_reason", $this->indent . "b. Reason for memory evaluation/tests:", array("23_memory_tests{@}=={@}yes"), "Required if you specified 'yes'");
        $this->addTextAreaElement("23_memory_test_results", $this->indent . "c. Results (if known):", array("23_memory_tests{@}=={@}yes"), "Required if you specified 'yes'");
        $this->form->addElement("select", "23_memory_test_disorder", $this->indent . "d. Known or identified for cognitive disorder:", $this->yesNo);
        $this->XINRegisterRule("23_memory_test_disorder", array("23_memory_tests{@}=={@}yes"), "Required if you specified 'yes'");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "24_brain_scan", "24. Has the participant ever had an MRI or CT brain scan done?", $this->yesNo);
        $this->form->addElement("static", null, $this->indent . "If yes:");
        $this->form->addElement("select", "24_brain_scan_age", $this->indent . "a. At what age?", $brain_scan_age); 
        $this->XINRegisterRule("24_brain_scan_age", array("24_brain_scan{@}=={@}yes"), "Required if you specified 'yes'");
        $this->addTextAreaElement("24_brain_scan_reason", $this->indent . "b. Reason for memory evaluation/tests:", array("24_brain_scan{@}=={@}yes"), "Required if you specified 'yes'");
        $this->addTextAreaElement("24_brain_scan_results", $this->indent . "c. Results (if known):", array("24_brain_scan{@}=={@}yes"), "Required if you specified 'yes'");
        //		$this->addTextAreaElement("24_brain_scan_no", $this->indent . "d. If no, reason:", array("24_brain_scan{@}=={@}no"), "Required if you specified 'no'");

        $this->form->addElement("select", "25_allergies", "25. Allergies:", $this->yesNo);
        $this->addTextAreaElement("allergies_1", $this->indent . "If yes, please specify:", array("25_allergies{@}=={@}yes"), "Required if you specified 'yes'");
        $this->form->addElement("static", null, "</br>");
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

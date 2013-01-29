<?php

require_once('RequiredIf.inc');


class NDB_BVL_Instrument_cdr extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

	var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
	var $usSo = array(null=>"", "usually"=>"Usually", "sometimes"=>"Sometimes", "not_answered"=>"Not Answered");
	var $usSoRaNa = array(null=>"", "usually"=>"Usually", "sometimes"=>"Sometimes", "rarely"=>"Rarely", "not_answered"=>"Not Answered");
	var $usSoRa = array(null=>"", "usually"=>"Usually", "sometimes"=>"Sometimes", "rarely"=>"Rarely", "dont_know"=>"Don't know", "not_answered"=>"Not Answered");
	var $loss = array(null=>"", "no_loss"=>"No loss", "some_loss"=>"Some loss", "severe_loss"=>"Severe loss", "not_answered"=>"Not Answered");

/*
	var $education_choices = array(null => "", "not_answered" => "Not Answered", "j_high" => "Junior High", "some_hs" => "Some Highschool", "some_college_12yr_degree" => "Some College 12yr Degree", "college_degree" => "College Degree", "some_grad_level" => "Some Graduate Level", "grad_degree" => "Graduate Degree");
*/	
	/*
	INSERT INTO test_names VALUES ('', 'cdr', 'Demographics', '0', '1');

	INSERT INTO instrument_subtests VALUES('', 'cdr', 'general_physical_page1', 'Exclusionary Factors', 1);
	INSERT INTO instrument_subtests VALUES('', 'cdr', 'general_physical_page2', 'Medical History or MRI/Sedation', 2);

	INSERT INTO test_battery VALUES ('', 'cdr', '150', '210', 'Y', 'Screening', '1');
	INSERT INTO test_battery VALUES ('', 'cdr', '300', '420', 'Y', 'Screening', '2');
	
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
		$this->testName = "cdr";           // test_names.Test_name
		$this->table = 'cdr';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken", "10_birthdate", "4_birthdate");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array("");

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_memory_problems_informant', '1_still_working', '1_memory_problems_subject', '1_date_subject_correct');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'Examiner', "6_independent_shopping_comments"); 
		
	  //   $this->localDefaults = array_merge($this->localDefaults, array("family_member_header"=>"Family member:", "age_death_header"=>"Age at death:", "cause_death_header"=>"Cause of death:", "memory_problems_header"=>"Memory problems:", "health_concerns_header"=>"Health concerns"));

		$config =& NDB_Config::singleton();
	        $this->dateOptions = array(
        	'language' => 'en',
        	'format'   => 'YMd',
        	'minYear'  => $config->getSetting('startYear') - 91,
        	'maxYear'  => $config->getSetting('startYear') - 51,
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
		if(ereg("cdr(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Clinical Dementia Rating");
        $this->form->addElement("static", null, "</br>");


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

        $this->form->addElement("header", null, "Clinical Dementia Rating");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("header", null, "Memory questions for informant");
		$this->form->addElement("select", "1_memory_problems_informant", "1. Does he/she have a problem with his/her memory or thinking: ", $this->yesNo);
		$this->form->addElement("select", "1a_consistent", "1a. If yes, is this a consistent problem (as opposed to inconsistent)?", $this->yesNo); 
		$this->XINRegisterRule("1a_consistent", array("1_memory_problems_informant{@}=={@}yes"), "Required if you specified 'yes'");
		$this->form->addElement("select", "2_recent_events", "2. Can he/she recall recent events?", $this->usSoRa); 
		$this->form->addElement("select", "3_items_list", "3. Can he/she remember a short list of items (shopping)?", $this->usSoRa); 
		$this->form->addElement("select", "4_memory_decline", "4. Has there been some decline in memory during the past year?", $this->yesNo); 
		$this->form->addElement("select", "5_memory_interference", "5. Is his/her memory impaired to such a degree that it would have interfered with his/her activities of daily life a few years ago (or pre-retirement activities)? (informant)", $this->yesNo); 
		$this->form->addElement("select", "6_major_event", "6. Does he/she completely forget a major event (e.g. trip, party, family wedding) within a few weeks of the event?", $this->usSoRaNa);
		$this->form->addElement("select", "7_details_major_event", "7. Does he/she forget pertinent details of the major event", $this->usSoRaNa);
		$this->form->addElement("select", "8_past_events", "8. Does he/she completely forget important information of the distant past (e.g. birthdate, wedding date, place of employment)?", $this->usSoRaNa);
        $this->form->addElement("static", null, "9. Tell me about some recent event in his/her life that he/she should remember. (For later testing, obtain details such as locatin of the event, time of day, participants, how long the event was, when it ended and how the subject or other participants got there.)");
		$this->addTextAreaElement("9_event_1wk", $this->indent . "Within 1 week:");
		$this->addTextAreaElement("9_event_1mo", $this->indent . "Within 1 month:");
		$this->addDateElement("10_birthdate", "10. When was he/she born?");
		$this->addTextAreaElement("10_birthplace", "11. Where was he/she born?");
        $this->form->addElement("static", null, "12. What was the last school he/she attended?");
		$this->addTextAreaElement("12_school_name", $this->indent . "Name:");
		$this->addTextAreaElement("12_school_place", $this->indent . "Place:");
//		$this->addTextAreaElement("12_school_grade", $this->indent . "Grade:");
		$this->addTextAreaElement("13_occupation", "13. What was his/her main occupation/job (or spouse's job if subject was not employed)?");
		$this->addTextAreaElement("14_last_occupation", "14. What was his/her last major job (or spouse's job if subject was not employed)?");
		$this->addTextAreaElement("15_retirement", "15. When did he/she (or spouse) retire and why?");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("header", null, "Orientation questions for informant");

		$orientation = array("1_date_informant"=>"1. Date of the month?", "2_month_informant"=>"2. Month?", "3_year_informant"=>"3. Year?", "4_day_week_informant"=>"4. Day of the week?", "5_time_relationships_informant"=>"5. Does he/she have difficulty with time relationships (when events happened in relation to each other)?", "6_familiar_way_informant"=>"6. Can he/she find his/her way about familiar streets?", "7_unfamiliar_way_informant"=>"7. How often does he/she know how to get from one place to another outside his/her neighbourhood?", "8_indoors_way_informant"=>"8. How often can he/she find his/her way about indoors?");

		foreach ($orientation as $field=>$value)
			$this->form->addElement("select", "$field", "$value", $this->usSoRa);

        	$this->form->addElement("static", null, "</br>");

        	$this->form->addElement("header", null, "Judgment and problem solving questions for informant");
        	$this->form->addElement("select", "1_problem_solving", "1. In general, if you had to rate his/her ability to solve problems at the present time, would you consider them:", array(null=>"", "good_as_ever"=>"As good as they have ever been", "good"=>"Good, but not as good as before", "fair"=>"Fair", "poor"=>"Poor", "none"=>"No ability at all", "not_answered"=>"Not Answered"));
        	$this->form->addElement("select", "2_money_coping", "2. Rate his/her ability to cope with small sums of money (e.g. make change, leave a tip):", $this->loss);
        	$this->form->addElement("select", "3_complex_transactions", "3. Rate his/her ability to handle complicated financial or business transactions (e.g. balance chequebook, pay bills):", $this->loss);
        	$this->form->addElement("select", "4_household_emergency", "4. Can he/she handle a household emergency (e.g. plumbing leak, small fire)?", array(null=>"", "as_before"=>"As well as before", "worse_trouble_thinking"=>"Worse than before because of trouble thinking", "worse_other"=>"Worse than before, another reason (specify)", "not_answered"=>"Not answered"));
	        $this->addTextAreaElement("4_household_emergency_other", $this->indent . "Other reason (specify):", array("4_household_emergency{@}=={@}worse_other"), "Required if specified 'other'");
        	$this->form->addElement("select", "5_understanding", "5. Can he/she understand situations or explanations?", $this->usSoRa);
        	$this->form->addElement("select", "6_behaviour", "6. Does he/she behave appropriately (i.e. in his/her usual (premorbid) manner in social situations and interactions with other people?", $this->usSoRa);
        	$this->form->addElement("static", null, "</br>");

	}

	function _page2()
	{
        $this->form->addElement("header", null, "Community participation questions for informant");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("static", null, "<b>Occupational</b>");
        $this->form->addElement("select", "1_still_working", "1. Is the subject still working?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_applicable"=>"N/A", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "2_memory_retirement", "2. Did memory or thinking problems contribute to the subject's decision to retire?", array(null=>"", "yes"=>"Yes", "no"=>"No", "dont_know"=>"Don't know", "not_applicable"=>"Not Applicable", "not_answered"=>"Not Answered"));
		$this->XINRegisterRule("2_memory_retirement", array("1_still_working{@}=={@}no"), "Required if specified 'no'");
        $this->form->addElement("select", "3_memory_work_difficulty", "3. Does the subject have significant difficulty in his/her job because of problems with memory or thinking?", array(null=>"", "rarely_never"=>"Rarely or never", "sometimes"=>"Sometimes", "usually"=>"Usually", "dont_know"=>"Don't know", "not_answered"=>"Not answered"));
		$this->XINRegisterRule("3_memory_work_difficulty", array("1_still_working{@}=={@}yes"), "Required if still working");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "<b>Social</b>");
        $this->form->addElement("select", "4_ever_drive", "4. Did the subject ever drive a car?", $this->yesNo);
        $this->form->addElement("select", "4_drive_now", $this->indent . "Does the subject drive a car now?", $this->yesNo);
		$this->XINRegisterRule("4_drive_now", array("4_ever_drive{@}=={@}yes"), "Required if ever drove");
        $this->form->addElement("select", "4_memory_problems", $this->indent . "If no, is this because of memory or thinking problems?", $this->yesNo); 
		$this->XINRegisterRule("4_memory_problems", array("4_drive_now{@}=={@}no"), "Required if specified 'no'");
        $this->form->addElement("select", "5_risks_now", "5. If he/she is still driving, are there problems or risks because of poor thinking?", $this->yesNo);
		$this->XINRegisterRule("5_risks_now", array("4_drive_now{@}=={@}yes"), "Required if driving now");
        $this->form->addElement("select", "6_independent_shopping", "6. Is he/she able to independently shop for needs?", array(null=>"", "rarely_never"=>"Rarely or never", "sometimes"=>"Sometimes", "usually"=>"Usually", "dont_know"=>"Don't know", "not_answered"=>"Not answered"));
//		$this->addTextAreaElement("6_independent_shopping_comments", $this->indent . "Additional notes:", array("6_independent_shopping_comments{@}=={@}NEVER_REQUIRED"));
               $this->addTextAreaElement("6_independent_shopping_comments", $this->indent . "Additional notes:");
                               $this->XINRegisterRule("6_independent_shopping_comments", array("6_independent_shopping_comments{@}=={@}NEVER_REQUIRED"));

        $this->form->addElement("select", "7_independent_activities", "7. Is he/she able to independently carry out activities outside the home?", array(null=>"", "rarely_never"=>"Rarely or never", "sometimes"=>"Sometimes", "usually"=>"Usually", "dont_know"=>"Don't know", "not_answered"=>"Not answered"));
        $this->form->addElement("select", "8_social_functions", "8. Is he/she taken to social functions outside a family home?", $this->yesNo);
		$this->addTextAreaElement("8_social_functions_specify", $this->indent . "If no, why not?", array("8_social_functions{@}=={@}no"), "Required if specified 'no'");
        $this->form->addElement("select", "9_observer_opinion", "9. Would a casual observer of the subject's behaviour think the subject was ill?", $this->yesNo);
        $this->form->addElement("select", "10_nursing_home_participation", "10. If in nursing home, does he/she participate well in social functions (mental alertness)?", $this->yesNo);
		$this->XINRegisterRule("10_nursing_home_participation",  array("10_nursing_home_participation{@}=={@}NEVER_REQUIRED"));
		$this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "<i>Is there enough information available to rate the subject's level of impairment in community participation? If not, please probe further.</i>");
        $this->form->addElement("static", null, "<i>Community participation: going to church, visiting with friends or family, political activities, professional organizations such as bar association, other professional groups, social clubs, service organizations, educational programs.</i>");
        $this->addTextAreaElement("community_participation_info", "Further information on community participation:", array("community_participation_info{@}=={@}NEVER_REQUIRED"));
		$this->form->addElement("static", null, "</br>");


        $this->form->addElement("header", null, "Home and Hobbies (H&H) Questions for Informant:");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");

		$this->addTextAreaElement("1a_household_chores_abilities", "1a. What changes have occurred in his/her ability to perform household chores?");
		$this->addTextAreaElement("1b_household_chores_well", "1b. What can he/she still do well?");
		$this->addTextAreaElement("2a_hobbies_abilities", "2a. What changes have occurred in his/her ability to perform hobbies?");
		$this->addTextAreaElement("2b_hobbies_well", "2b. What can he/she still do well?");
		$this->addTextAreaElement("3_nursing_home_abilities", "3. If in a nursing home, what can he/she no longer do well (H&H)?", array("3_nursing_home_abilities{@}=={@}NEVER_REQUIRED"));
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("header", null, "Home and Hobbies (H&H) Questions for Informant:");
        $this->form->addElement("select", "4_household_task_performance", "4. Ability to perform household tasks:", array(null=>"", "0_no_loss"=>"0 No loss", "0.5"=>"0.5", "1_severe_loss"=>"1 Severe loss"));
		$this->addTextAreaElement("4_household_task_performance_specify", $this->indent . "Please describe:", array("4_household_task_performance_specify{@}=={@}NEVER_REQUIRED"));
		$this->form->addElement("select", "5_chores_level", "5. Is he/she able to perform household chores at the level of:", array(null=>"", "normal_function"=>"Normal function in usual activities", "usual_activities_lower_function"=>"Functions in usual activities but not at usual level", "some_independent_function"=>"Functions independently in some activities", "limited_function"=>"Functions in limited activities only", "no_function"=>"No meaningful function", "not_answered"=>"Not Answered"));
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "<i>Is there enough information available to rate the subject's level of impairment in home & hobbies? If not, please probe further.</i>");
        $this->form->addElement("static", null, "<i>Homemaking tasks: cooking, laundry, cleaning, grocery shopping, taking out garbage, yard work, simple care, maintenance and basic home repair.</i>");
        $this->form->addElement("static", null, "<i>Hobbies: sewing, painting, handicrafts, reading, entertaining, photography, gardening, going to theatre or symphony, woodworking, participation in sports.</i>");
        $this->addTextAreaElement("home_hobbies_info", "Further information on home & hobbies:", array("home_hobbies_info{@}=={@}NEVER_REQUIRED"));
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("header", null, "Personal Care Questions for Informant");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "What is your estimate of his/her mental ability in the following areas:");


		$this->form->addElement("select", "a_dressing", $this->indent . "a. Dressing (Blessed Dementia Scale)" , array(null=>"", "0"=>"0 Unaided", "1"=>"1 Occasionally misplaced buttons, etc.", "2"=>"2 Wrong sequence commonly forgotten items", "3"=>"3 Unable to dress", "not_answered"=>"Not Answered")); 
		$this->form->addElement("select", "b_grooming", $this->indent . "b. Washing, grooming", array(null=>"", "0"=>"0 Unaided", "1"=>"1 Needs prompting", "2"=>"2 Sometimes needs help", "3"=>"3 Always or nearly always needs help", "not_answered"=>"Not answered")); 
		$this->form->addElement("select", "c_eating", $this->indent . "c. Eating habits", array(null=>"", "0"=>"0 Cleanly; proper utensils", "1"=>"1 Messily; spoon", "2"=>"2 Simple solids", "3"=>"3 Has to be fed completely", "not_answered"=>"Not Answered")); 
		$this->form->addElement("select", "d_bladder_bowel", $this->indent . "d. Bladder and bowel control (Blessed Dementia Scale)", array(null=>"", "0"=>"0 Normal complete control", "1"=>"1 Occasionally wets bed", "2"=>"2 Frequently wets bed", "3"=>"3 Doubly incontinent", "not_answered"=>"Not Answered")); 
        $this->form->addElement("static", null, "*A box-score of 1 can be considered if the subject's personal care is impaired compard with before, even if they do not receive prompting.");

		$this->form->addElement("static", null, "</br>");
//		$this->nextPage();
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

	function _page3()
	{
		$this->form->addElement("header", null, "Memory Questions for Subject");
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "1_memory_problems_subject", "1. Do you have problems with memory or thinking?", $this->yesNo);
		$this->form->addElement("static", null, "2. A few moments ago your (spouse, etc.) told me a few recent experiences you had. Will you tell me something about those? (Prompt for details, if needed, such as location of the event, time of day, participants, how long the event was, when it ended and how the subject or other participants got there.)");
		$this->form->addElement("select", "2_event_recollection_1wk", $this->indent . "Within 1 week", array(null=>"", "0"=>"0 Largely incorrect", "0.5"=>"0.5", "1"=>"1 Largely correct", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "2_event_recollection_1mo", $this->indent . "Within 1 month", array(null=>"", "0"=>"0 Largely incorrect", "0.5"=>"0.5", "1"=>"1 Largely correct", "not_answered"=>"Not Answered"));
		$this->form->addElement("static", null, "3. I will give you a name and address to remember for a few minutes. Repeat this name and address after me (repeat until the phrase is correctly repeated or to a maximum of three trials. Check elements repeated correctly in each trial):");

		for ($i = 1; $i<4; $i++)
	{	
/*{
	        	$group[] =&$this->form->createElement("advcheckbox", "3_memory_john_$i", null, "John", null, array("unchecked", "checked"));
        	 	$group[] =&$this->form->createElement("advcheckbox", "3_memory_brown_$i", null, "Brown", null, array("unchecked", "checked"));
                	$this->form->addGroup($group, null, $this->indent . "Trial $i", $this->_GUIDelimiter, false);
                	unset($group);
        	 	$group[] =&$this->form->createElement("advcheckbox", "3_memory_42_$i", null, "42", null, array("unchecked", "checked"));
		 	$group[] =&$this->form->createElement("advcheckbox", "3_memory_address_$i", null, "Market Street,", null, array("unchecked", "checked"));

 	 		$group[] =&$this->form->createElement("advcheckbox", "3_memory_toronto_$i", null, "Toronto", null, array("unchecked", "checked"));
                	$this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
                	unset($group);
			$this->form->addElement("static", null, "</br>");
*/
			$this->form->addElement("advcheckbox", "3_memory_john_$i", null, "$i. John", null, array("unchecked", "checked"));
			$this->form->addElement("advcheckbox", "3_memory_brown_$i", null, $this->indent . "Brown", null, array("unchecked", "checked"));
			$this->form->addElement("advcheckbox", "3_memory_42_$i", null, $this->indent . "42", null, array("unchecked", "checked"));
			$this->form->addElement("advcheckbox", "3_memory_address_$i", null, $this->indent . "Market Street,", null, array("unchecked", "checked"));
			$this->form->addElement("advcheckbox", "3_memory_toronto_$i", null, $this->indent . "Toronto", null, array("unchecked", "checked"));
			$this->form->addElement("static", null, "</br>");
	}	
		
		$this->addDateElement("4_birthdate", "4. When were you born?");
		$this->addTextAreaElement("5_birthplace", "5. Where were you born?"); 
		$this->form->addElement("static", null, "6. What was the last school you attended?");
		$this->addTextAreaElement("6_school_name", $this->indent . "Name:"); 
		$this->addTextAreaElement("6_school_place", $this->indent . "Place:"); 
//		$this->addTextAreaElement("6_school_grade", $this->indent . "Grade:"); 
		$this->addTextAreaElement("7_main_job", "7. What was your main occupation/job (or spouse if not employed)?"); 
		$this->addTextAreaElement("8_last_job", "8. What was your last major job (or spouse if not employed)?"); 
		$this->addTextAreaElement("9_retirement", "9. When did you (or spouse) retire and why?"); 
		$this->form->addElement("static", null, "10. Repeat the name and address I asked you to remember (check elements repeated correctly):");

	/*
	        $group[] =&$this->form->createElement("advcheckbox", "10_memory_john", null, "John", null, array("unchecked", "checked"));
        	$group[] =&$this->form->createElement("advcheckbox", "10_memory_brown", null, "Brown", null, array("unchecked", "checked"));
                $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
                unset($group);
        	$group[] =&$this->form->createElement("advcheckbox", "10_memory_42", null, "42", null, array("unchecked", "checked"));
		$group[] =&$this->form->createElement("advcheckbox", "10_memory_address", null, "Market Street,", null, array("unchecked", "checked"));
 	 	$group[] =&$this->form->createElement("advcheckbox", "10_memory_toronto", null, "Toronto", null, array("unchecked", "checked"));
                $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
                unset($group);
		$this->form->addElement("static", null, "</br>");

		*/

		$this->form->addElement("advcheckbox", "10_memory_john", null, "John", null, array("unchecked", "checked"));
		$this->form->addElement("advcheckbox", "10_memory_brown", null, "Brown", null, array("unchecked", "checked"));
		$this->form->addElement("advcheckbox", "10_memory_42", null, "42", null, array("unchecked", "checked"));
		$this->form->addElement("advcheckbox", "10_memory_address", null, "Market Street,", null, array("unchecked", "checked"));
		$this->form->addElement("advcheckbox", "10_memory_toronto", null, "Toronto", null, array("unchecked", "checked"));
		$this->form->addElement("static", null, "</br>");
	}


	function _page4()
	{
		
		$this->form->addElement("header", null, "Orientation Questions for Subject");
		$this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", null, "<i>Record the subject's answer verbatim for each question</i>");
		$this->form->addElement("static", null, "</br>");

		$orientation = array("1_date_subject"=>"1. What is the date today?", "2_weekday_subject"=>"2. What day of the week is it?", "3_month_subject"=>"3. What is the month?", "4_year_subject"=>"4. What is the year?", "5_place_subject"=>"5. What is the name of this place?", "6_city_subject"=>"6. What town or city are we in?", "7_time_subject"=>"7. What time is it?", "8_know_informant"=>"8. Does the subject know who the informant is (in your judgment)?");

		foreach ($orientation as $field=>$value)
		{
			$this->addTextAreaElement("$field", "$value");
			$this->form->addElement("select", "{$field}_correct", $this->indent . "Correct?", array(null=>"", "correct"=>"Correct", "incorrect"=>"Incorrect", "not_answered"=>"Not Answered"));
		//$this->form->addElement("static", null, "</br>");
		}


		$this->form->addElement("static", null, "</br>");
		$this->form->addElement("header", null, "Judgment and Problem Solving Questions for Subject");
		$this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", null, "<i>If initial response by subject does not merit a grade 0, press the matter to identify the subject's best understanding of the problem. Circle nearest response.</i>");
		$this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", null, "<b>Similarities:</b>");
		$this->form->addElement("static", null, $this->indent . "<i>Example: How are a pencil and pen alike? (writing instruments)</i>");
		$this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", null, $this->indent . "How are these things alike?");
		$this->form->addElement("select", "1_turnip_cauliflower", $this->indent . "1. turnip - cauliflower", array(null=>"", "0"=>"0 Vegetables", "1"=>"1 Edible foods, living things, can be cooked, etc.", "2"=>"2 Answers not pertinent; differences; buy them", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "2_desk_bookcase", $this->indent . "2. desk - bookcase", array(null=>"", "0"=>"0 Furniture, office furniture; both hold books", "1"=>"1 Wooden, legs", "2"=>"2 Not pertinent; differences", "not_answered"=>"Not Answered"));
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("static", null, "<b>Differences:</b>");
		$this->form->addElement("static", null, $this->indent . "<i>Example: What is the difference between sugar and vinegar? (sweet vs. sour)</i>");
		$this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", null, $this->indent . "What are the differences between these things?");
		$this->form->addElement("select", "3_lie_mistake", $this->indent . "3. lie - mistake", array(null=>"", "0"=>"0 One deliberate, one unintentional", "1"=>"1 One bad the other good - or explains only one", "2"=>"2 Anything else, similarities", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "4_river_canal", $this->indent . "4. river - canal", array(null=>"", "0"=>"0 Natural - artificial", "2"=>"2 Anything else", "not_answered"=>"Not Answered"));
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("static", null, "<b>Calculations:</b>");
		$this->addTextElement("5_nickels_dollar", $this->indent . "5. How many nickels in a dollar?");
		$this->form->addElement("select", "5_nickels_dollar_correct", $this->indent . $this->indent ."Correct?", array(null=>"", "correct"=>"Correct", "incorrect"=>"Incorrect", "not_answered"=>"Not Answered"));
		$this->addTextElement("6_quarters_675", $this->indent . "6. How many quarters in $6.75?");
		$this->form->addElement("select", "6_quarters_675_correct", $this->indent . $this->indent ."Correct?", array(null=>"", "correct"=>"Correct", "incorrect"=>"Incorrect", "not_answered"=>"Not Answered"));
		$this->addTextElement("7_subtraction", $this->indent . "7. Subtract 3 from 20 and keep subtracting 3 from each new number all the way down."); 
		$this->form->addElement("static", null, $this->indent . $this->indent . "<i>Enter as such: a,b,c,d,e,f </i>");
		$this->form->addElement("select", "7_subtraction_correct", $this->indent . $this->indent . "Correct?", array(null=>"", "correct"=>"Correct", "incorrect"=>"Incorrect", "not_answered"=>"Not Answered"));

		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("static", null, "<b>Judgment:</b>");
		$this->form->addElement("select", "8_friend_strange_city", "8. Upon arriving in a strange city, how would you locate a friend that you wished to see?", array(null=>"", "0"=>"0 Phone book, city hall directory, call mutual friend", "1"=>"1 Call police, call operator (usually will not give address", "2"=>"2 No clear response", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "9_subject_own_assessment", "9. In your opinion, what is the subject's assessment of his/her own disability and station in life and uderstanding of why he/she is present at the examination?", array(null=>"", "good"=>"Good insight", "partial"=>"Partial insight", "little"=>"Little insight", "not_answered"=>"Not Answered"));
		$this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "cdr", "<b>Clinical Dementia Rating (CDR)</b>", array(null=>"", "0"=>"0", "0.5"=>"0.5", "1"=>"1", "2"=>"2", "3"=>"3", "not_answered"=>"Not Answered"));
		$this->form->addElement("static", null, "<i>Score only as decline from previous usual level due to cognitive loss, not impairment due to other factors.</i>");
		$this->form->addElement("static", null, "</br>");

	}
	
}
?>

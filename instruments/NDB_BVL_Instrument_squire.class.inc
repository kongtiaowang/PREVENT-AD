<?php

require_once('RequiredIf.inc');


class NDB_BVL_Instrument_squire extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;


    var $evaluation = array(null=>"", "-4_worse"=>"-4 Worse than before", "-3"=>"-3", "-2"=>"-2", "-1"=>"-1", "0_same"=>"0 Same as before", "1"=>"1", "2"=>"2", "3"=>"3", "4_better"=>"4 Better than ever before", "not_answered"=>"Not Answered");
/*
	var $education_choices = array(null => "", "not_answered" => "Not Answered", "j_high" => "Junior High", "some_hs" => "Some Highschool", "some_college_12yr_degree" => "Some College 12yr Degree", "college_degree" => "College Degree", "some_grad_level" => "Some Graduate Level", "grad_degree" => "Graduate Degree");
*/	
	/*
	INSERT INTO test_names VALUES ('', 'inclusion_exclusion', 'Demographics', '0', '1');

	INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'squire_page1', 'Exclusionary Factors', 1);
	INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'squire_page2', 'Medical History or MRI/Sedation', 2);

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
		$this->testName = "squire";           // test_names.Test_name
		$this->table = 'squire';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_recall_names_memories');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID'); 
		
	     $this->localDefaults = array_merge($this->localDefaults, array());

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
		if(ereg("squire(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Squire Subjective Memory Questionnaire");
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

		$this->form->addElement("header", null, "Squire Subjective Memory Questionnaire");
        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "1_recall_names_memories", "1. My ability to search through my mind and recall names or memories I know are there", $this->evaluation);
		$this->form->addElement("select", "2_relatives_judge_memory", "2. I think my relatives and acquaintances now judge my memory to be", $this->evaluation);
		$this->form->addElement("select", "3_recall_really_try", "3. My ability to recall things when I really try", $this->evaluation);
		$this->form->addElement("select", "4_memory_things_learned", "4. My ability to hold in my memory things I have learned", $this->evaluation);

		$this->form->addElement("select", "5_remember_month_from_now", "5. If I were asked about it a month from now, my ability to remember facts about this form I am filling out would be", $this->evaluation);
		$this->form->addElement("select", "6_past_memory_available", "6. My ability to make a past memory that is 'on the tip of my tongue' available", $this->evaluation);
		$this->form->addElement('select', "7_recall_long_time_ago", "7. My ability to recall things that happened a long time ago", $this->evaluation);
		$this->form->addElement("select", "8_remember_names_faces", "8. My ability to remember the names and faces of people I meet", $this->evaluation);
		$this->form->addElement("select", "9_remember_what_doing", "9. My ability to remember what I was doing after I have taken my mind off it for a few minutes", $this->evaluation);
		$this->form->addElement("select", "10_remember_over_year_ago", "10. My ability to remember things that have happened more than a year ago", $this->evaluation);
		$this->form->addElement("select", "11_remember_reading_tv", "11. My ability now to remember what I read and what I watch on television", $this->evaluation);
		$this->form->addElement("select", "12_recall_childhood_events", "12. My ability to recall things that happened during my childhood", $this->evaluation);
		$this->form->addElement("select", "13_know_going_to_remember", "13. My ability to know when the things I am paying attention to are going to stick in my memory", $this->evaluation);
		$this->form->addElement("select", "14_understand_explanations", "14. My ability to make sense out of what people explain to me", $this->evaluation);
		$this->form->addElement("select", "15_recall_minutes_ago", "15. My ability to reach back in my memory and recall what happened a few minutes ago", $this->evaluation);
		$this->form->addElement("select", "16_ability_pay_attention_surroundings", "16. My ability to pay attention to what goes on around me", $this->evaluation);
		$this->form->addElement("select", "17_alertness_surroundings", "17. My general alertness to things happening around me", $this->evaluation);
		$this->form->addElement("select", "18_ability_follow_conversation", "18. My ability to follow what people are saying", $this->evaluation);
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
}
?>

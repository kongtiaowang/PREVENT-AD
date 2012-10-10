<?php

require_once('RequiredIf.inc');


class NDB_BVL_Instrument_Naproxen_F3 extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;


	var $yesNo = array(null=>"", "yes"=>"Yes, a change", "no"=>"No, no change", "dont_know"=>"Don't know", "not_answered"=>"Not Answered");
/*
	var $education_choices = array(null => "", "not_answered" => "Not Answered", "j_high" => "Junior High", "some_hs" => "Some Highschool", "some_college_12yr_degree" => "Some College 12yr Degree", "college_degree" => "College Degree", "some_grad_level" => "Some Graduate Level", "grad_degree" => "Graduate Degree");
*/	
	/*
	INSERT INTO test_names VALUES ('', 'inclusion_exclusion', 'Demographics', '0', '1');

	INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'Naproxen_F3_page1', 'Exclusionary Factors', 1);
	INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'Naproxen_F3_page2', 'Medical History or MRI/Sedation', 2);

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
		$this->testName = "Naproxen_F3";           // test_names.Test_name
		$this->table = 'Naproxen_F3';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_judgment_problems');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'Examiner'); 
		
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
		if(ereg("Naproxen_F3(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Naproxen_F3 Dementia Screening Interview");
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

		$this->form->addElement("header", null, "Naproxen Trial 3 month visit");
        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "1_judgment_problems", "1. Does your family member have problems with judgment (problems making decisions, bad financial decisions, problems with thinking, etc.)?", $this->yesNo);
		$this->form->addElement("select", "2_less_interest", "2. Does your family member show less interest in hobbies/activities?", $this->yesNo);
		$this->form->addElement("select", "3_repeat", "3. Does your family member repeat the same things over and over (questions, stories, or statements)?", $this->yesNo);
		$this->form->addElement("select", "4_trouble_learning_tool", "4. Does your family member have trouble learning how to use a tool, appliance, or gadget (e.g., VCR, computer, microwave, remote control)?", $this->yesNo);

		$this->form->addElement("select", "5_forget_month_year", "5. Does your family member forget the correct month or year?", $this->yesNo);
		$this->form->addElement("select", "6_trouble_financial_affairs", "6. Does your family member have trouble handling complicated financial affairs (balancing checkbook, income taxes, paying bills, etc.)?", $this->yesNo);
		$this->form->addElement('select', "7_trouble_appointments", "7. Does your family member have trouble remembering appointments?", $this->yesNo);
        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "8_daily_memory_trouble", "8. Does your family member have daily problems with thinking or memory?", $this->yesNo);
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

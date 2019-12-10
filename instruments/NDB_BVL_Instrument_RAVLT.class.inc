<?php

class NDB_BVL_Instrument_RAVLT extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

	/*
	INSERT INTO test_names VALUES ('', 'inclusion_exclusion', 'Demographics', '0', '1');

	INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'handedness_page1', 'Exclusionary Factors', 1);
	INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'handedness_page2', 'Medical History or MRI/Sedation', 2);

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

	function setup($commentID = NULL, $page = NULL){
		$this->formType="XIN";
		$this->form = new LorisForm('test_form');
		$this->page = $page;            // page label (number or
		// string - used by
		// user-defined child classes)

		// set the object properties
		$this->testName = "RAVLT";           // test_names.Test_name
		$this->table = 'RAVLT';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', 'test_language');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate'); 
		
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
		if(preg_match("/RAVLT(_page[0-9]+)/",$this->page,$matches)){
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
            $this->form->addElement("header", null, "Rey Auditory Verbal Learning Test");
            $this->form->addElement("static", null, "</br>");

            // automatically adds examiner & date of administration
            $this->_addMetadataFields();

	}

        function _page1() {

            // display test name
            $this->form->addElement("header", null, "Rey Auditory Verbal Learning Test");
            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("select", "Test_Version", "Test version", array(null=>"", "1"=>"1", "2"=>"2", "3"=>"3"));
            $this->form->addElement("select", "test_language", "Test language", array(null=>"", "eng"=>"eng", "fr"=>"fr"));

            $this->form->addElement("static", null, "</br>");

            $this->addTextElement("ListA_Recall1_Correct_Answers", "List A Recall 1 Correct Answers:");
            $this->addTextElement("ListA_Recall1_Repetitions", "List A Recall 1 Repetitions:");
            $this->addTextElement("ListA_Recall1_Incorrect_Answers", "List A Recall 1 Incorrect Answers:");
            $this->addTextElement("ListA_Recall2_Correct_Answers", "List A Recall 2 Correct Answers:");
            $this->addTextElement("ListA_Recall2_Repetitions", "List A Recall 2 Repetitions:");
            $this->addTextElement("ListA_Recall2_Incorrect_Answers", "List A Recall 2 Incorrect Answers:");
            $this->addTextElement("ListA_Recall3_Correct_Answers", "List A Recall 3 Correct Answers:");
            $this->addTextElement("ListA_Recall3_Repetitions", "List A Recall 3 Repetitions:");
            $this->addTextElement("ListA_Recall3_Incorrect_Answers", "List A Recall 3 Incorrect Answers:");
            $this->addTextElement("ListA_Recall4_Correct_Answers", "List A Recall 4 Correct Answers:");
            $this->addTextElement("ListA_Recall4_Repetitions_Answers", "List A Recall 4 Repetitions Answers:");
            $this->addTextElement("ListA_Recall4_Incorrect_Answers", "List A Recall 4 Incorrect Answers:");
            $this->addTextElement("ListA_Recall5_Correct_Answers", "List A Recall 5 Correct Answers:");
            $this->addTextElement("ListA_Recall5_Repetitions", "List A Recall 5 Repetitions:");
            $this->addTextElement("ListA_Recall5_Incorrect_Answers", "List a Recall 5 Incorrect Answers:");

            $this->form->addElement("static", null, "</br>");

            $this->addTextElement("ListB_Recall_Correct_Answers", "List B Recall Correct Answers:");
            $this->addTextElement("ListB_Recall_Repetitions", "List B Recall Repetitions:");
            $this->addTextElement("ListB_Recall_Incorrect_Answers", "List B Recall Incorrect Answers:");
            $this->addTextElement("ListB_Recall_Intrusions_ListA", "List B Recall Intrusions List A:");

            $this->form->addElement("static", null, "</br>");

            $this->addTextElement("ListA_ImmediateRecall_Correct_Answers", "List A Immediate Recall Correct Answers:");
            $this->addTextElement("ListA_ImmediateRecall_Repetitions", "List A Immediate Recall Repetitions:");
            $this->addTextElement("ListA_ImmediateRecall_Incorrect_Answers", "List A Immediate Recall Incorrect Answers:");
            $this->addTextElement("ListA_ImmediateRecall_Intrusions_ListB", "List A Immediate Recall Intrusions List B:");

            $this->form->addElement("static", null, "</br>");

            $this->addTextElement("ListA_Delayed_Recall_Correct_Answer", "List A Delayed Recall Correct Answer:");
            $this->addTextElement("ListA_Delayed_Recall_Repetitions", "List A Delayed Recall Repetitions:");
            $this->addTextElement("ListA_Delayed_Recall_Incorrect_Answers", "List A Delayed Recall Incorrect Answers:");
            $this->addTextElement("ListA_Delayed_Recall_Intrusions_B", "List A Delayed Recall Intrusions B:");

            $this->form->addElement("static", null, "</br>");

            $this->addTextElement("List_A_Recognition_Recognized", "List A Recognition Recognized:");
            $this->addTextElement("List_A_Recognition_Forgotten", "List A Recognition Forgotten:");
            $this->addTextElement("List_A_Recognition_False_Positive", "List A Recognition False Positive:");

            $this->form->addElement("static", null, "</br>");

//            $this->form->addElement("static", "z_score", "Z Score:");

        }

        function score() {

            if ($this->_determineDataEntryCompletionStatus() == "Incomplete")
                return;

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

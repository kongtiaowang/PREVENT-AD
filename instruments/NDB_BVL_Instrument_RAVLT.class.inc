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

            $this->form->addElement("static", "List_A_Sum_Trials_1_5", "List A Sum Trials 1-5");
            $this->form->addElement("static", "z_score_trial_1", "Z Score Trial 1:");
            $this->form->addElement("static", "z_score_trials_1_5", "Z Score Trials 1-5:");
            $this->form->addElement("static", "z_score_interference_list", "Z Score Interference List:");
            $this->form->addElement("static", "z_score_immediate_recall", "Z Score Immediate Recall:");
            $this->form->addElement("static", "z_score_delayed_recall", "Z Score Delayed Recall:");

        }

        function score() {

            if ($this->_determineDataEntryCompletionStatus() == "Incomplete")
                return;

            $db =& Database::singleton();
            $sessionid = $db->pselectOne("SELECT sessionid from flag where CommentID=:cid", array("cid"=>$this->commentID));
            $candid = $db->pselectOne("SELECT candid from session where id=:sid", array("sid"=>$sessionid));
            $sex = $db->pselectOne("SELECT Gender from candidate where candid=:cid", array("cid"=>$candid));

            $query_candidate_age = $db->pselectOne("select Candidate_Age from RAVLT where CommentId=:cid", array('cid'=>$this->commentID));
            if (!empty($query_candidate_age)) {
                $age = floor(($query_candidate_age)/12);
            }

            $eligibility = $db->pselectOne("SELECT ID FROM session WHERE Visit_label='PREEL00' AND CandID=$candid", array());
            $general_information_commentid = $db->pselectOne("SELECT commentid from flag where sessionid={$eligibility} and test_name='general_information'", array());
            $education = $db->pselectOne("SELECT 4_education from general_information where CommentID=:cid", array("cid"=>$general_information_commentid));

            $ListA_Recall1_Correct_Answers = $db->pselectOne("SELECT ListA_Recall1_Correct_Answers FROM RAVLT WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $trials = $db->pselectRow("SELECT ListA_Recall1_Correct_Answers, ListA_Recall2_Correct_Answers, ListA_Recall3_Correct_Answers, ListA_Recall4_Correct_Answers, ListA_Recall5_Correct_Answers FROM RAVLT WHERE CommentID=:cid", array("cid"=>$this->commentID));
            foreach ($trials as $trial => $value) {
                $List_A_Sum_Trials_1_5 = $List_A_Sum_Trials_1_5 + $value;
            }
            $ListB_Recall_Correct_Answers = $db->pselectOne("SELECT ListB_Recall_Correct_Answers FROM RAVLT WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $ListA_ImmediateRecall_Correct_Answers = $db->pselectOne("SELECT ListA_ImmediateRecall_Correct_Answers FROM RAVLT WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $ListA_Delayed_Recall_Correct_Answer = $db->pselectOne("SELECT ListA_Delayed_Recall_Correct_Answer FROM RAVLT WHERE CommentID=:cid", array("cid"=>$this->commentID));

            if ($sex == "Male") {
                $sex_score = 1;
            } elseif ($sex == "Female") {
                $sex_score = 0;
            }

            $z_score_trial_1_sex_score = 1.019 * $sex_score;
            $z_score_trial_1_age_score = 0.049 * $age;
            $z_score_trial_1_education_score = 0.100 * $education;
            $z_score_trial_1 = ($ListA_Recall1_Correct_Answers - 8.236 - $z_score_trial_1_sex_score - $z_score_trial_1_age_score + $z_score_trial_1_education_score) / 1.948;

            $z_score_trials_1_5_sex_score = 7.081 * $sex_score;
            $z_score_trials_1_5_age_score = 0.277 * $age;
            $z_score_trials_1_5_education_score = 0.675 * $education;
            $z_score_trials_1_5 = ($List_A_Sum_Trials_1_5 - 61.332 - $z_score_trials_1_5_sex_score - $z_score_trials_1_5_age_score + $z_score_trials_1_5_education_score) / 9.2;

            $z_score_interference_list_sex_score = 0.699 * $sex_score;
            $z_score_interference_list_age_score = 0.059 * $age;
            $z_score_interference_list_education_score = 0.068 * $education;
            $z_score_interference_list = ($ListB_Recall_Correct_Answers - (8.198 - $z_score_interference_list_sex_score - $z_score_interference_list_age_score + $z_score_interference_list_education_score)) / 1.657;

            $z_score_immediate_recall_sex_score = 1.987 * $sex_score;
            $z_score_immediate_recall_age_score = 0.047 * $age;
            $z_score_immediate_recall_education_score = 0.188 * $education;
            $z_score_immediate_recall = ($ListA_ImmediateRecall_Correct_Answers - (11.773 - $z_score_immediate_recall_sex_score - $z_score_immediate_recall_age_score + $z_score_immediate_recall_education_score)) / 2.724;

            $z_score_delayed_recall_sex_score = 2.314 * $sex_score;
            $z_score_delayed_recall_age_score = 0.064 * $age;
            $z_score_delayed_recall_education_score = 0.171 * $education;
            $z_score_delayed_recall = ($ListA_Delayed_Recall_Correct_Answer - (13.412 - $z_score_delayed_recall_sex_score - $z_score_delayed_recall_age_score + $z_score_delayed_recall_education_score)) / 2.778;

            $db->update("RAVLT",array('List_A_Sum_Trials_1_5'=>$List_A_Sum_Trials_1_5, 'z_score_trial_1'=>$z_score_trial_1, 'z_score_trials_1_5'=>$z_score_trials_1_5, 'z_score_interference_list'=>$z_score_interference_list, 'z_score_immediate_recall'=>$z_score_immediate_recall, 'z_score_delayed_recall'=>$z_score_delayed_recall),array('CommentID'=>$this->commentID));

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

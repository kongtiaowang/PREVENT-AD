<?php

class NDB_BVL_Instrument_DKEFS extends NDB_BVL_Instrument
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
		$this->testName = "DKEFS";           // test_names.Test_name
		$this->table = 'DKEFS';              // name of database table corresponding to instrument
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
		if(preg_match("/DKEFS(_page[0-9]+)/",$this->page,$matches)){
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
            $this->form->addElement("header", null, "Delis–Kaplan Executive Function System");
            $this->form->addElement("static", null, "</br>");

            // automatically adds examiner & date of administration
            $this->_addMetadataFields();

	}

        function _page1() {

            // display test name
            $this->form->addElement("header", null, "Delis–Kaplan Executive Function System");
            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("select", "Test_Version", "Test version", array(null=>"", "not_applicable"=>"N/A"));
            $this->form->addElement("select", "test_language", "Test language", array(null=>"", "eng"=>"eng", "fr"=>"fr"));

            $this->form->addElement("static", null, "</br>");

            $this->addTextElement("Stroop_Condition1_scaled_score", "Condition1 Scaled Score:");
            $this->addTextElement("Stroop_Condition2_scaled_score", "Condition2 Scaled Score:");
            $this->addTextElement("Stroop_Condition3_scaled_score", "Condition3 Scaled Score:");
            $this->addTextElement("Stroop_Condition4_scaled_score", "Condition4 Scaled Score:");

            $this->form->addElement("static", null, "</br>");

            $this->addTextElement("Stroop_Condition1_2_composite_scaled_score", "Condition1+2 Composite Scaled Score:");

            $this->form->addElement("static", null, "</br>");

            $this->addTextElement("Stroop_Condition3vs1_contrast_scaled_score", "Condition3vs1 Contrast Scaled Score:");
            $this->addTextElement("Stroop_Condition4vs1_2_contrast_scaled_score", "Condition4vs1+2 Contrast Scaled Score:");
            $this->addTextElement("Stroop_Condition4vs3_contrast_scaled_score", "Condition4vs3 Contrast Scaled Score:");

            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("static", "z_score_Stroop_Condition1_scaled_score", "Z Score Condition1 Scaled Score:");
            $this->form->addElement("static", "z_score_Stroop_Condition2_scaled_score", "Z Score Condition2 Scaled Score:");
            $this->form->addElement("static", "z_score_Stroop_Condition3_scaled_score", "Z Score Condition3 Scaled Score:");
            $this->form->addElement("static", "z_score_Stroop_Condition4_scaled_score", "Z Score Condition4 Scaled Score:");

        }

        function score() {

            if ($this->_determineDataEntryCompletionStatus() == "Incomplete")
                return;

            $db =& Database::singleton();

            $Stroop_Condition1_scaled_score = $db->pselectOne("SELECT Stroop_Condition1_scaled_score FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $z_score_Stroop_Condition1_scaled_score = ($Stroop_Condition1_scaled_score - 10.0) / 3.0;

            $Stroop_Condition2_scaled_score = $db->pselectOne("SELECT Stroop_Condition2_scaled_score FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $z_score_Stroop_Condition2_scaled_score = ($Stroop_Condition2_scaled_score - 10.0) / 3.0;

            $Stroop_Condition3_scaled_score = $db->pselectOne("SELECT Stroop_Condition3_scaled_score FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $z_score_Stroop_Condition3_scaled_score = ($Stroop_Condition3_scaled_score - 10.0) / 3.0;

            $Stroop_Condition4_scaled_score = $db->pselectOne("SELECT Stroop_Condition4_scaled_score FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $z_score_Stroop_Condition4_scaled_score = ($Stroop_Condition4_scaled_score - 10.0) / 3.0;

            $set = array("z_score_Stroop_Condition1_scaled_score"=>$z_score_Stroop_Condition1_scaled_score, "z_score_Stroop_Condition2_scaled_score"=>$z_score_Stroop_Condition2_scaled_score, "z_score_Stroop_Condition3_scaled_score"=>$z_score_Stroop_Condition3_scaled_score, "z_score_Stroop_Condition4_scaled_score"=>$z_score_Stroop_Condition4_scaled_score);

            if (!empty($this->commentID)) {
                $db->update($this->table, $set, array("CommentID"=>$this->commentID));
            }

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

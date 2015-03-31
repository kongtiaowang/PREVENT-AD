<?php

require_once('RequiredIf.inc');


class NDB_BVL_Instrument_handedness extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $scoreLabels = array(
/*           "total",*/
           "difference",
           "cumulative_total",
           "result", 
           "interpretation",
           "left_total",
           "right_total",
           );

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

	function setup($commentID, $page){
		$this->formType="XIN";
		$this->form = new HTML_Quickform('test_form');
		$this->page = $page;            // page label (number or
		// string - used by
		// user-defined child classes)

		// set the object properties
		$this->testName = "handedness";           // test_names.Test_name
		$this->table = 'handedness';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', 'test_done');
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
		if(ereg("handedness(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Edinburgh Handedness Inventory");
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

        $options = array(null=>"", "L"=>"L", "LL"=>"LL", "R"=>"R", "RR"=>"RR", "LR"=>"LR", "not_answered"=>"Not Answered");

		$this->form->addElement("header", null, "Edinburgh Handedness Inventory");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "test_done", "Was this test done at this visit?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->addTextAreaElement("test_done_no_reason", $this->indent . "If no, specify reason:", array("test_done{@}=={@}no"), "Required if test not done");
		$this->form->addElement("select", "1_writing", "1. Writing", $options);
        $this->XINRegisterRule("1_writing", array("test_done{@}!={@}no"), "Required if test done");
		$this->form->addElement("select", "2_drawing", "2. Drawing", $options);
        $this->XINRegisterRule("2_drawing", array("test_done{@}!={@}no"), "Required if test done");
		$this->form->addElement("select", "3_throwing", "3. Throwing", $options);
        $this->XINRegisterRule("3_throwing", array("test_done{@}!={@}no"), "Required if test done");
        $this->form->addElement("select", "4_scissors", "4. Scissors", $options);
        $this->XINRegisterRule("4_scissors", array("test_done{@}!={@}no"), "Required if test done");
		$this->form->addElement("select", "5_toothbrush", "5. Toothbrush", $options);
        $this->XINRegisterRule("5_toothbrush", array("test_done{@}!={@}no"), "Required if test done");
		$this->form->addElement("select", "6_knife", "6. Knife (without fork)", $options);
        $this->XINRegisterRule("6_knife", array("test_done{@}!={@}no"), "Required if test done");
		$this->form->addElement('select', "7_spoon", "7. Spoon", $options);
        $this->XINRegisterRule("7_spoon", array("test_done{@}!={@}no"), "Required if test done");
		$this->form->addElement("select", "8_broom", "8. Broom (upper hand)", $options);
        $this->XINRegisterRule("8_broom", array("test_done{@}!={@}no"), "Required if test done");
		$this->form->addElement("select", "9_match", "9. Striking match (match)", $options);
        $this->XINRegisterRule("9_match", array("test_done{@}!={@}no"), "Required if test done");
		$this->form->addElement("select", "10_box", "10. Opening box (lid)", $options);
        $this->XINRegisterRule("10_box", array("test_done{@}!={@}no"), "Required if test done");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("static", "left_total", "<b>Left Total</b>");
        $this->form->addElement("static", "right_total", "<b>Right Total</b>");
        $this->form->addElement("static", "difference", "<b>Difference</b>");
        $this->form->addElement("static", "cumulative_total", "<b>Cumulative Total</b>");
        $this->form->addElement("static", "result", "<b>Result</b>");
        $this->form->addElement("static", "interpretation", "<b>Interpretation based on Result (x):</b>");
        $this->form->addElement("static", null, $this->indent . "x < -40: Left-handed");
        $this->form->addElement("static", null, $this->indent . "-40 <= x <= 40: Ambidextrous");
        $this->form->addElement("static", null, $this->indent . "40 < x: Right-handed");
        $this->form->addElement("static", null, "</br>");

	}
	
    function score() {

        //null scores
        $this->_nullScores($this->scoreLabels);

        //get the saved scores
        $db =& Database::singleton();
        if(PEAR::isError($db)) {
            return PEAR::raiseError ("Could not connect to database".$db->getMessage());
        }

        $scores['cumulative_total'] = 0;
        $left = 0;
        $right = 0;

        $questions = array("1_writing", "2_drawing", "3_throwing", "4_scissors", "5_toothbrush", "6_knife", "7_spoon", "8_broom", "9_match", "10_box");

        foreach ($questions as $question) {
            $answer = $db->selectOne("SELECT $question FROM $this->table WHERE CommentID = '$this->commentID'");
            if (PEAR::isError($answer)) {
                return PEAR::raiseError("Could not retrieve scores: " . $answer->getMessage());
            }

            if ($answer == "L") {
                $left += 1;
                $scores['cumulative_total'] += 1;
            }
            if ($answer == "R") {
                $right += 1;
                $scores['cumulative_total'] += 1;
            }
            if ($answer == "LL") {
                $left += 2;
                $scores['cumulative_total'] += 2;    
            }
            if ($answer == "RR") {
                $right += 2;
                $scores['cumulative_total'] += 2; 
            }
            if ($answer == "LR") {
                $left += 1;
                $right += 1;
                $scores['cumulative_total'] += 2;    
            }
        }

        /* $total = $db->selectOne("SELECT total FROM $this->table WHERE CommentID = '$this->commentID'");
         if (PEAR::isError($question_answer)) {
            return PEAR::raiseError("Could not retrieve scores: " . $total->getMessage());   
         }*/

         if ($left === 0) {
            $scores['left_total'] = null;
         } else {
            $scores['left_total'] = $left;
         }
         if ($right === 0) {
            $scores['right_total'] = null;
         } else {
            $scores['right_total'] = $right;
         }

         //if no score values, don't calculate and set fields to null
         if ($scores['cumulative_total'] === 0) {
            $scores['cumulative_total'] = null;
            $scores['difference'] = null;
            $scores['result'] = null;
            $scores['interpretation'] = null;
         } else {
            $scores['difference'] = $right - $left;
            $scores['result'] = round(($scores['difference'] / $scores['cumulative_total'] ) * 100, 2);
            if ($scores['result'] < - 40)
               $scores['interpretation'] = 'Left-handed';
            elseif ($scores['result'] >= -40 && $scores['result'] <= 40)
               $scores['interpretation'] = 'Ambidextrous';
            else
               $scores['interpretation'] = 'Right-handed';
         }

         // save scores
         $resultScores = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));
         if($db->isError($resultScores)) {
            return PEAR::raiseError("Could not save total score: ". $resultScores->getMessage());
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

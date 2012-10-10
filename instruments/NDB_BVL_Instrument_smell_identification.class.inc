<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_smell_identification extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $scoreOptions = array(null=>"", "0"=>"0", "1"=>"1", "not_answered"=>"Not Answered");

    var $scoreLabels = array(
        "total_score"
    );
    
    
	/*
	insert into test_names values('', 'smell_identification', 'Smell Identificaion', '0', '1', NULL);

	INSERT INTO instrument_subtests VALUES('', 'smell_identification', 'smell_identification_page1', 'Smell Identification', 1);

	insert into test_battery values('', 'smell_identification', '18000', '33000', 'Y', 'Visit', '1', NULL, '1');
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
		$this->testName = "smell_identification";           // test_names.Test_name
		$this->table = 'smell_identification';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', 'q1');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'Examiner', "comments", 'total_score'); 
		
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
		if(ereg("smell_identification(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "The Smell Identification Test");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
		// automatically adds examiner & date of administration
		$this->_addMetadataFields();
		
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
	}

	function _page1(){
		
		$this->form->addElement('header', 'instrument_title', "The Smell Identification Test");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "test_language", "Was this test done in English or French?", array(null=>"", "english"=>"English", "french"=>"French", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "smoke_now", "Do you smoke?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->addTextElement("smoke_now_cigarettes_day", $this->indent . "Cigarettes/day:", array("smoke_now{@}=={@}yes"), "Required if smoke");
        $this->addTextElement("smoke_now_cigars_day", $this->indent . "Cigars/day:", array("smoke_now{@}=={@}yes"), "Required if smoke");
        $this->addTextElement("smoke_now_other", $this->indent . "Other:", array("smoke_now{@}=={@}yes"), "Required if smoke");
        $this->form->addElement("select", "smoke_inhale", "Do you inhale?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("smoke_inhale", array("smoke_now{@}=={@}yes"), "Required if smoke");
        $this->addTextElement("smoke_now_start", "When did you start?", array("smoke_now{@}=={@}yes"), "Required if smoke");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "smoke_ever", "Have you ever smoked?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule('smoke_ever', array('smoke_now{@}=={@}no|not_answered'), 'Required if do not smoke now');
        $this->addTextElement("smoke_ever_start", $this->indent . "If yes, when did you start?", array("smoke_ever{@}=={@}yes"), "Required if smoked");
        $this->addTextElement("smoke_ever_stop", $this->indent . "When did you stop?", array("smoke_ever{@}=={@}yes"), "Required if smoked");
        $this->addTextElement("smoke_ever_cigarettes_day", $this->indent . "Cigarettes/day:", array("smoke_ever{@}=={@}yes"), "Required if smoked");
        $this->addTextElement("smoke_ever_cigars_day", $this->indent . "Cigars/day:", array("smoke_ever{@}=={@}yes"), "Required if smoked");
        $this->addTextElement("smoke_ever_other", $this->indent . "Other:", array("smoke_ever{@}=={@}yes"), "Required if smoked");
        $this->form->addElement("select", "smoke_smell_ability", "Did your smell ability change after stopping?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule('smoke_smell_ability', array("smoke_ever{@}=={@}yes"), "Required if smoked");
        $this->addTextAreaElement("smoke_smell_ability_how", $this->indent . "If yes, how?", array("smoke_smell_ability{@}=={@}yes"), "Required if smell ability changed");

        $question = "This odor smells most like: ";
		$this->form->addElement('header', null, "Part 1");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "q1", "1. $question", array(null=>"", "a"=>"a. gasoline", "b"=>"b. pizza", "c"=>"c. peanuts", "d"=>"d. lilac", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q2", "2. $question", array(null=>"", "a"=>"a. dill pickle", "b"=>"b. bubble gum", "c"=>"c. wintergreen", "d"=>"d. watermelon", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q3", "3. $question", array(null=>"", "a"=>"a. tomato", "b"=>"b. licorice", "c"=>"c. strawberry", "d"=>"d. menthol", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q4", "4. $question", array(null=>"", "a"=>"a. whiskey", "b"=>"b. honey", "c"=>"c. lime", "d"=>"d. cherry", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q5", "5. $question", array(null=>"", "a"=>"a. grass", "b"=>"b. pizza", "c"=>"c. motor oil", "d"=>"d. pineapple", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q6", "6. $question", array(null=>"", "a"=>"a. skunk", "b"=>"b. mint", "c"=>"c. fruit punch", "d"=>"d. cola", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q7", "7. $question", array(null=>"", "a"=>"a. banana", "b"=>"b. garlic", "c"=>"c. cherry", "d"=>"d. motor oil", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q8", "8. $question", array(null=>"", "a"=>"a. motor oil", "b"=>"b. clove", "c"=>"c. chili", "d"=>"d. banana", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q9", "9. $question", array(null=>"", "a"=>"a. clove", "b"=>"b. lilac", "c"=>"c. leather", "d"=>"d. apple", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q10", "10. $question", array(null=>"", "a"=>"a. skunk", "b"=>"b. coconut", "c"=>"c. cedar", "d"=>"d. honey", "not_answered"=>"Not Answered"));

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement('header', null, "Part 2");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "q11", "11. $question", array(null=>"", "a"=>"a. chocolate", "b"=>"b. banana", "c"=>"c. onion", "d"=>"d. fruit punch", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q12", "12. $question", array(null=>"", "a"=>"a. gasoline", "b"=>"b. fruit punch", "c"=>"c. menthol", "d"=>"d. pumpkin pie", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q13", "13. $question", array(null=>"", "a"=>"a. licorice", "b"=>"b. pineapple", "c"=>"c. cheddar cheese", "d"=>"d. cherry", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q14", "14. $question", array(null=>"", "a"=>"a. chocolate", "b"=>"b. cherry", "c"=>"c. coconut", "d"=>"d. cheddar cheese", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q15", "15. $question", array(null=>"", "a"=>"a. cola", "b"=>"b. cinammon", "c"=>"c. pine", "d"=>"d. coconut", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q16", "16. $question", array(null=>"", "a"=>"a. rose", "b"=>"b. lemon", "c"=>"c. peach", "d"=>"d. gasoline", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q17", "17. $question", array(null=>"", "a"=>"a. strawberry", "b"=>"b. dill pickle", "c"=>"c. chocolate", "d"=>"d. cedar", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "q18", "18. $question", array(null=>"", "a"=>"a. cedar", "b"=>"b. gasoline", "c"=>"c. lemon", "d"=>"d. root beer", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q19", "19. $question", array(null=>"", "a"=>"a. lemon", "b"=>"b. chocolate", "c"=>"c. root beer", "d"=>"d. black pepper", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q20", "20. $question", array(null=>"", "a"=>"a. menthol", "b"=>"b. apple", "c"=>"c. gingerbread", "d"=>"d. cheddar cheese", "not_answered"=>"Not Answered"));

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement('header', null, "Part 3");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "q21", "21. $question", array(null=>"", "a"=>"a. lilac", "b"=>"b. chili", "c"=>"c. coconut", "d"=>"d. whiskey", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q22", "22. $question", array(null=>"", "a"=>"a. turpentine", "b"=>"b. apple", "c"=>"c. skunk", "d"=>"d. chili", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q23", "23. $question", array(null=>"", "a"=>"a. chocolate", "b"=>"b. peach", "c"=>"c. leather", "d"=>"d. pizza", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q24", "24. $question", array(null=>"", "a"=>"a. root beer", "b"=>"b. watermelon", "c"=>"c. banana", "d"=>"d. smoke", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q25", "25. $question", array(null=>"", "a"=>"a. pineapple", "b"=>"b. dill pickle", "c"=>"c. root beer", "d"=>"d. peach", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q26", "26. $question", array(null=>"", "a"=>"a. smoke", "b"=>"b. whiskey", "c"=>"c. pineapple", "d"=>"d. onion", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q27", "27. $question", array(null=>"", "a"=>"a. musk", "b"=>"b. garlic", "c"=>"c. leather", "d"=>"d. lime", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "q28", "28. $question", array(null=>"", "a"=>"a. cheddar cheese", "b"=>"b. orange", "c"=>"c. bubble gum", "d"=>"d. turpentine", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q29", "29. $question", array(null=>"", "a"=>"a. lime", "b"=>"b. wintergreen", "c"=>"c. pumpkin pie", "d"=>"d. leather", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q30", "30. $question", array(null=>"", "a"=>"a. chili", "b"=>"b. menthol", "c"=>"c. orange", "d"=>"d. watermelon", "not_answered"=>"Not Answered"));

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement('header', null, "Part 4");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "q31", "31. $question", array(null=>"", "a"=>"a. watermelon", "b"=>"b. peanut", "c"=>"c. rose", "d"=>"d. paint thinner", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q32", "32. $question", array(null=>"", "a"=>"a. chocolate", "b"=>"b. gingerbread", "c"=>"c. grass", "d"=>"d. strawberry", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q33", "33. $question", array(null=>"", "a"=>"a. dill pickle", "b"=>"b. grass", "c"=>"c. smoke", "d"=>"d. peach", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q34", "34. $question", array(null=>"", "a"=>"a. pine", "b"=>"b. smoke", "c"=>"c. lilac", "d"=>"d. orange", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q35", "35. $question", array(null=>"", "a"=>"a. pizza", "b"=>"b. turpentine", "c"=>"c. clove", "d"=>"d. grape", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q36", "36. $question", array(null=>"", "a"=>"a. motor oil", "b"=>"b. pumpkin pie", "c"=>"c. rose", "d"=>"d. lemon", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q37", "37. $question", array(null=>"", "a"=>"a. soap", "b"=>"b. black pepper", "c"=>"c. licorice", "d"=>"d. peanut", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "q38", "38. $question", array(null=>"", "a"=>"a. orange", "b"=>"b. musk", "c"=>"c. cola", "d"=>"d. natural gas", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q39", "39. $question", array(null=>"", "a"=>"a. lime", "b"=>"b. rose", "c"=>"c. mint", "d"=>"d. bubble gum", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q40", "40. $question", array(null=>"", "a"=>"a. peanuts", "b"=>"b. lemon", "c"=>"c. apple", "d"=>"d. root beer", "not_answered"=>"Not Answered"));
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        $this->addTextAreaElement("comments", "Comments:");
        $this->XINRegisterRule("comments", array('comments{@}=={@}NEVER_REQUIRED'));
        $this->addTextAreaElement("question_order", "Question order:");
        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", "total_score", "<b>Total score:</b>");
		$this->form->addElement("select", "diagnosis", "<b>Olfactory diagnosis:</b>", array(null=>"", "normosmia"=>"Normosmia", "mild_microsmia"=>"Mild Microsmia", "moderate_microsmia"=>"Moderate Microsmia", "severe_microsmia"=>"Severe Microsmia", "total_anosmia"=>"Total Anosmia", "probable_malingering"=>"Probable Malingering", "not_answered"=>"Not Answered"));
        $this->form->addElement("static", null, "</br>");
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


        function score()
        {

//       if($this->_determineDataEntryCompletionStatus() == "Incomplete") 
  //              return;


        //null scores
        $this->_nullScores($this->scoreLabels);

        //get the saved scores
        $db =& Database::singleton();
        if(PEAR::isError($db)) {
                        return PEAR::raiseError ("Could not connect to database".$db->getMessage());
        }

        $questions = array();
        for ($i=1; $i<41; $i++)
        {
            array_push($questions, "q$i");
        }
        
        $scores['total_score'] = 0;

        foreach ($questions as $question)
        {
            $question_answer = $db->selectOne("SELECT $question FROM $this->table WHERE CommentID = '$this->commentID'");
            if (PEAR::isError($question_answer)) {
                return PEAR::raiseError("Could not retrieve scores: " . $question_answer->getMessage());
            }

            $correct_answer = $db->selectOne("SELECT Answer from smell_identification_lookup where Question = '$question'");
            if (substr($question_answer, 0, 1) == $correct_answer)
                $scores['total_score'] +=1;
        }

        // save scores
        $resultScores = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));
        if($db->isError($resultScores)) {
                return PEAR::raiseError("Could not save total score: ". $resultScores->getMessage());
                }
        }

}
?>

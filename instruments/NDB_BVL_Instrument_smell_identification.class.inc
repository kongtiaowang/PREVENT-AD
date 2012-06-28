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
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'total_score'); //, 'visuospatial_score', 'naming_score', 'attention_numbers_score', 'attention_letters_score', 'attention_subtractions_score', 'language_repeat_score', 'language_fluency_score', 'abstraction_score', 'delayed_recall_score', 'orientation_score', 'total_score');
		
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
        $this->form->addElement("select", "ethnicity", "Ethnic background:", array(null=>"", "white"=>"White", "black"=>"Black", "oriental"=>"Oriental", "other"=>"Other", "not_answered"=>"Not Answered"));
        $this->addTextElement("ethnicity_other", $this->indent . "If other, explain:", array("ethnicity{@}=={@}other"), "Required if 'other' ethnicity");
        $this->form->addElement("select", "smell_problems", "Do you suffer from smell problems?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "taste_problems", "Do you suffer from taste problems?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->addTextAreaElement("smell_taste_problems", $this->indent . "Explain:", array("smell_problems{@}=={@}yes"), "Required if smell or taste problems" );
        $this->form->addElement("select", "smoke_now", "Do you smoke?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->addTextElement("smoke_now_cigarettes_day", $this->indent . "Cigarettes/day:", array("smoke_now{@}=={@}yes"), "Required if smoke");
        $this->addTextElement("smoke_now_cigars_day", $this->indent . "Cigars/day:", array("smoke_now{@}=={@}yes"), "Required if smoke");
        $this->addTextElement("smoke_now_other", $this->indent . "Other:", array("smoke_now{@}=={@}yes"), "Required if smoke");
        $this->form->addElement("select", "smoke_inhale", "Do you inhale?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("smoke_inhale", array("smoke_now{@}=={@}yes"), "Required if smoke");
        $this->addTextElement("smoke_now_start", "When did you start?", array("smoke_now{@}=={@}yes"), "Required if smoke");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "smoke_ever", "Have you ever smoked?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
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

		$this->form->addElement("select", "q1", "1. $question", array(null=>"", "a_gasoline"=>"a. gasoline", "b_pizza"=>"b. pizza", "c_peanuts"=>"c. peanuts", "d_lilac"=>"d. lilac", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q2", "2. $question", array(null=>"", "a_dill_pickle"=>"a. dill pickle", "b_bubble_gum"=>"b. bubble gum", "c_wintergreen"=>"c. wintergreen", "d_watermelon"=>"d. watermelon", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q3", "3. $question", array(null=>"", "a_tomato"=>"a. tomato", "b_licorice"=>"b. licorice", "c_strawberry"=>"c. strawberry", "d_menthol"=>"d. menthol", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q4", "4. $question", array(null=>"", "a_whiskey"=>"a. whiskey", "b_honey"=>"b. honey", "c_lime"=>"c. lime", "d_cherry"=>"d. cherry", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q5", "5. $question", array(null=>"", "a_grass"=>"a. grass", "b_pizza"=>"b. pizza", "c_motor_oil"=>"c. motor oil", "d_pineapple"=>"d. pineapple", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q6", "6. $question", array(null=>"", "a_skunk"=>"a. skunk", "b_mint"=>"b. mint", "c_fruit_punch"=>"c. fruit punch", "d_cola"=>"d. cola", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q7", "7. $question", array(null=>"", "a_banana"=>"a. banana", "b_garlic"=>"b. garlic", "c_cherry"=>"c. cherry", "d_motor_oil"=>"d. motor oil", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q8", "8. $question", array(null=>"", "a_motor_oil"=>"a. motor oil", "b_clove"=>"b. clove", "c_chili"=>"c. chili", "d_banana"=>"d. banana", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q9", "9. $question", array(null=>"", "a_clove"=>"a. clove", "b_lilac"=>"b. lilac", "c_leather"=>"c. leather", "d_apple"=>"d. apple", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q10", "10. $question", array(null=>"", "a_skunk"=>"a. skunk", "b_coconut"=>"b. coconut", "c_cedar"=>"c. cedar", "d_honey"=>"d. honey", "not_answered"=>"Not Answered"));

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement('header', null, "Part 2");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "q11", "11. $question", array(null=>"", "a_chocolate"=>"a. chocolate", "b_banana"=>"b. banana", "c_onion"=>"c. onion", "d_fruit_punch"=>"d. fruit punch", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q12", "12. $question", array(null=>"", "a_gasoline"=>"a. gasoline", "b_fruit_punch"=>"b. fruit punch", "c_menthol"=>"c. menthol", "d_pumpkin_pie"=>"d. pumpkin pie", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q13", "13. $question", array(null=>"", "a_licorice"=>"a. licorice", "b_pineapple"=>"b. pineapple", "c_cheddar_cheese"=>"c. cheddar cheese", "d_cherry"=>"d. cherry", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q14", "14. $question", array(null=>"", "a_chocolate"=>"a. chocolate", "b_cherry"=>"b. cherry", "c_coconut"=>"c. coconut", "d_cheddar_cheese"=>"d. cheddar cheese", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q15", "15. $question", array(null=>"", "a_cola"=>"a. cola", "b_cinammon"=>"b. cinammon", "c_pine"=>"c. pine", "d_coconut"=>"d. coconut", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q16", "16. $question", array(null=>"", "a_rose"=>"a. rose", "b_lemon"=>"b. lemon", "c_peach"=>"c. peach", "d_gasoline"=>"d. gasoline", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q17", "17. $question", array(null=>"", "a_strawberry"=>"a. strawberry", "b_dill_pickle"=>"b. dill pickle", "c_chocolate"=>"c. chocolate", "d_cedar"=>"d. cedar", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "q18", "18. $question", array(null=>"", "a_cedar"=>"a. cedar", "b_gasoline"=>"b. gasoline", "c_lemon"=>"c. lemon", "d_root_beer"=>"d. root beer", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q19", "19. $question", array(null=>"", "a_lemon"=>"a. lemon", "b_chocolate"=>"b. chocolate", "c_root_beer"=>"c. root beer", "d_black_pepper"=>"d. black pepper", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q20", "20. $question", array(null=>"", "a_menthol"=>"a. menthol", "b_apple"=>"b. apple", "c_gingerbread"=>"c. gingerbread", "d_cheddar_cheese"=>"d. cheddar cheese", "not_answered"=>"Not Answered"));

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement('header', null, "Part 3");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "q21", "21. $question", array(null=>"", "a_lilac"=>"a. lilac", "b_chili"=>"b. chili", "c_coconut"=>"c. coconut", "d_whiskey"=>"d. whiskey", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q22", "22. $question", array(null=>"", "a_turpentine"=>"a. turpentine", "b_apple"=>"b. apple", "c_skunk"=>"c. skunk", "d_chili"=>"d. chili", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q23", "23. $question", array(null=>"", "a_chocolate"=>"a. chocolate", "b_peach"=>"b. peach", "c_leather"=>"c. leather", "d_pizza"=>"d. pizza", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q24", "24. $question", array(null=>"", "a_root_beer"=>"a. root beer", "b_watermelon"=>"b. watermelon", "c_banana"=>"c. banana", "d_smoke"=>"d. smoke", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q25", "25. $question", array(null=>"", "a_pineapple"=>"a. pineapple", "b_dill pickle"=>"b. dill pickle", "c_root_beer"=>"c. root beer", "d_peach"=>"d. peach", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q26", "26. $question", array(null=>"", "a_smoke"=>"a. smoke", "b_whiskey"=>"b. whiskey", "c_pineapple"=>"c. pineapple", "d_onion"=>"d. onion", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q27", "27. $question", array(null=>"", "a_musk"=>"a. musk", "b_garlic"=>"b. garlic", "c_leather"=>"c. leather", "d_lime"=>"d. lime", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "q28", "28. $question", array(null=>"", "a_cheddar_cheese"=>"a. cheddar cheese", "b_orange"=>"b. orange", "c_bubble_gum"=>"c. bubble gum", "d_turpentine"=>"d. turpentine", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q29", "29. $question", array(null=>"", "a_lime"=>"a. lime", "b_wintergreen"=>"b. wintergreen", "c_pumpkin_pie"=>"c. pumpkin pie", "d_leather"=>"d. leather", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q30", "30. $question", array(null=>"", "a_chili"=>"a. chili", "b_menthol"=>"b. menthol", "c_orange"=>"c. orange", "d_watermelon"=>"d. watermelon", "not_answered"=>"Not Answered"));

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement('header', null, "Part 4");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "q31", "31. $question", array(null=>"", "a_watermelon"=>"a. watermelon", "b_peanut"=>"b. peanut", "c_rose"=>"c. rose", "d_paint_thinner"=>"d. paint thinner", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q32", "32. $question", array(null=>"", "a_mint"=>"a. mint", "b_gingerbread"=>"b. gingerbread", "c_grass"=>"c. grass", "d_strawberry"=>"d. strawberry", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q33", "33. $question", array(null=>"", "a_dill_pickle"=>"a. dill pickle", "b_grass"=>"b. grass", "c_smoke"=>"c. smoke", "d_peach"=>"d. peach", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q34", "34. $question", array(null=>"", "a_pine"=>"a. pine", "b_smoke"=>"b. smoke", "c_lilac"=>"c. lilac", "d_orange"=>"d. orange", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q35", "35. $question", array(null=>"", "a_pizza"=>"a. pizza", "b_turpentine"=>"b. turpentine", "c_clove"=>"c. clove", "d_grape"=>"d. grape", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q36", "36. $question", array(null=>"", "a_motor_oil"=>"a. motor oil", "b_pumpkin_pie"=>"b. pumpkin pie", "c_rose"=>"c. rose", "d_lemon"=>"d. lemon", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q37", "37. $question", array(null=>"", "a_soap"=>"a. soap", "b_black_pepper"=>"b. black pepper", "c_licorice"=>"c. licorice", "d_peanut"=>"d. peanut", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "q38", "38. $question", array(null=>"", "a_orange"=>"a. orange", "b_musk"=>"b. musk", "c_cola"=>"c. cola", "d_natural_gas"=>"d. natural gas", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q39", "39. $question", array(null=>"", "a_lime"=>"a. lime", "b_rose"=>"b. rose", "c_mint"=>"c. mint", "d_bubble_gum"=>"d. bubble gum", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q40", "40. $question", array(null=>"", "a_peanut"=>"a. peanut", "b_lemon"=>"b. lemon", "c_apple"=>"c. apple", "d_root_beer"=>"d. root beer", "not_answered"=>"Not Answered"));

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", "total_score", "<b>Total score:</b>");
        $this->form->addElement("static", null, "</br>");
            /*
        	$this->form->addElement("static", null, $this->indent . "<i>Added 1pt if education <= 12yrs</i>");
        	$this->form->addElement("static", null, $this->indent . "<i>Normal: >= 26/30</i>");
        	$this->form->addElement("static", null, "</br>");
            */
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

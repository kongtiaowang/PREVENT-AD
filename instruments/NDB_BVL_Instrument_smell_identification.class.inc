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
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'total_score'); 
		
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

		$this->form->addElement("select", "q1", "1. $question", array(null=>"", "a"=>"a. gasoline/essence", "b"=>"b. pizza/pizza", "c"=>"c. peanuts/cacahuetes", "d"=>"d. lilac/lilas", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q2", "2. $question", array(null=>"", "a"=>"a. dill pickle/cornichon", "b"=>"b. bubble gum/chewing gum", "c"=>"c. wintergreen/noix", "d"=>"d. watermelon/pasteque", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q3", "3. $question", array(null=>"", "a"=>"a. tomato/tomate", "b"=>"b. licorice/reglisse", "c"=>"c. strawberry/fraise", "d"=>"d. menthol/menthol", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q4", "4. $question", array(null=>"", "a"=>"a. whiskey/biere", "b"=>"b. honey/miel", "c"=>"c. lime/vanille", "d"=>"d. cherry/cerise (artificielle)", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q5", "5. $question", array(null=>"", "a"=>"a. grass/herbe", "b"=>"b. pizza/pizza", "c"=>"c. motor oil/huile de moteur", "d"=>"d. pineapple/ananas", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q6", "6. $question", array(null=>"", "a"=>"a. skunk/chien", "b"=>"b. mint/menthe", "c"=>"c. fruit punch/poisson", "d"=>"d. cola/Coca-Cola", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q7", "7. $question", array(null=>"", "a"=>"a. banana/banane", "b"=>"b. garlic/ail", "c"=>"c. cherry/cerise", "d"=>"d. motor oil/huile de moteur", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q8", "8. $question", array(null=>"", "a"=>"a. motor oil/talc", "b"=>"b. clove/clou de girofle", "c"=>"c. chili/spaghetti", "d"=>"d. banana/banane", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q9", "9. $question", array(null=>"", "a"=>"a. clove/clou de girofle", "b"=>"b. lilac/lilas", "c"=>"c. leather/cuir", "d"=>"d. apple/pomme", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q10", "10. $question", array(null=>"", "a"=>"a. skunk/chien", "b"=>"b. coconut/noix de coco", "c"=>"c. cedar/tomate", "d"=>"d. honey/miel", "not_answered"=>"Not Answered"));

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement('header', null, "Part 2");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "q11", "11. $question", array(null=>"", "a"=>"a. chocolate/chocolat", "b"=>"b. banana/banane", "c"=>"c. onion/oignon", "d"=>"d. fruit punch/peche", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q12", "12. $question", array(null=>"", "a"=>"a. gasoline/cuir", "b"=>"b. fruit punch/punch", "c"=>"c. menthol/menthol", "d"=>"d. pumpkin pie/citron", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q13", "13. $question", array(null=>"", "a"=>"a. licorice/talc", "b"=>"b. pineapple/ananas", "c"=>"c. cheddar cheese/fromage (cheddar)", "d"=>"d. cherry/cerise", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q14", "14. $question", array(null=>"", "a"=>"a. chocolate/white-spirit", "b"=>"b. cherry/cerise", "c"=>"c. coconut/noix de coco", "d"=>"d. cheddar cheese/fromage (cheddar)", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q15", "15. $question", array(null=>"", "a"=>"a. cola/Coca-Cola", "b"=>"b. cinammon/cannelle", "c"=>"c. pine/pin", "d"=>"d. coconut/noix de coco", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q16", "16. $question", array(null=>"", "a"=>"a. rose/rose", "b"=>"b. lemon/citron", "c"=>"c. peach/peche", "d"=>"d. gasoline/essence", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q17", "17. $question", array(null=>"", "a"=>"a. strawberry/fraise", "b"=>"b. dill pickle/cornichon", "c"=>"c. chocolate/chocolat", "d"=>"d. cedar/cedre", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "q18", "18. $question", array(null=>"", "a"=>"a. cedar/cedre", "b"=>"b. gasoline/essence", "c"=>"c. lemon/citron", "d"=>"d. root beer/pneu", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q19", "19. $question", array(null=>"", "a"=>"a. lemon/citron", "b"=>"b. chocolate/chocolat", "c"=>"c. root beer/pneu", "d"=>"d. black pepper/poivre", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q20", "20. $question", array(null=>"", "a"=>"a. menthol/menthol", "b"=>"b. apple/talc", "c"=>"c. gingerbread/pomme", "d"=>"d. cheddar cheese/fromage (cheddar)", "not_answered"=>"Not Answered"));

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement('header', null, "Part 3");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "q21", "21. $question", array(null=>"", "a"=>"a. lilac/lilas", "b"=>"b. chili/spaghetti", "c"=>"c. coconut/noix de coco", "d"=>"d. whiskey/biere", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q22", "22. $question", array(null=>"", "a"=>"a. turpentine/essence de terebenthine", "b"=>"b. apple/savon", "c"=>"c. skunk/chien", "d"=>"d. chili/spaghetti", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q23", "23. $question", array(null=>"", "a"=>"a. chocolate/chocolat", "b_peach"=>"b. peach/peche", "c"=>"c. leather/cuir", "d"=>"d. pizza/pizza", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q24", "24. $question", array(null=>"", "a"=>"a. root beer/pneu", "b"=>"b. watermelon/pasteque", "c"=>"c. banana/banane", "d"=>"d. smoke/fumee", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q25", "25. $question", array(null=>"", "a"=>"a. pineapple/ananas", "b"=>"b. dill pickle/cornichon", "c"=>"c. root beer/pneu", "d"=>"d. peach/poivre", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q26", "26. $question", array(null=>"", "a"=>"a. smoke/fumee", "b"=>"b. whiskey/biere", "c"=>"c. pineapple/ananas", "d"=>"d. onion/oignon", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q27", "27. $question", array(null=>"", "a"=>"a. musk/Coca-Cola", "b"=>"b. garlic/ail", "c"=>"c. leather/essence de terebenthine", "d"=>"d. lime/framboise", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "q28", "28. $question", array(null=>"", "a"=>"a. cheddar cheese/fromage (cheddar)", "b"=>"b. orange/orange", "c"=>"c. bubble gum/spaghetti", "d"=>"d. turpentine/essence de terebenthine", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q29", "29. $question", array(null=>"", "a"=>"a. lime/framboise", "b"=>"b. wintergreen/noix", "c"=>"c. pumpkin pie/poisson", "d"=>"d. leather/cuir", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q30", "30. $question", array(null=>"", "a"=>"a. chili/biere", "b"=>"b. menthol/menthol", "c"=>"c. orange/orange", "d"=>"d. watermelon/pasteque", "not_answered"=>"Not Answered"));

        $this->form->addElement("static", null, "</br>");
		$this->form->addElement('header', null, "Part 4");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement("select", "q31", "31. $question", array(null=>"", "a"=>"a. watermelon/pasteque", "b"=>"b. peanut/cacahuetes", "c"=>"c. rose/rose", "d"=>"d. paint thinner/white-spirit", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q32", "32. $question", array(null=>"", "a"=>"a. chocolate/menthe", "b"=>"b. gingerbread/pomme", "c"=>"c. grass/herbe", "d"=>"d. strawberry/fraise", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q33", "33. $question", array(null=>"", "a"=>"a. dill pickle/cornichon", "b"=>"b. grass/herbe", "c"=>"c. smoke/fumee", "d"=>"d. peach/peche", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q34", "34. $question", array(null=>"", "a"=>"a. pine/pin", "b"=>"b. smoke/fumee", "c"=>"c. lilac/lilas", "d"=>"d. orange/orange", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q35", "35. $question", array(null=>"", "a"=>"a. pizza/pizza", "b"=>"b. turpentine/essence de terebenthine", "c"=>"c. clove/clou de girofle", "d"=>"d. grape/raisin", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q36", "36. $question", array(null=>"", "a"=>"a. motor oil/huile de moteur", "b"=>"b. pumpkin pie/vanille", "c"=>"c. rose/rose", "d"=>"d. lemon/citron", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q37", "37. $question", array(null=>"", "a"=>"a. soap/savon", "b"=>"b. black pepper/poivre", "c"=>"c. licorice/talc", "d"=>"d. peanut/cacahuetes", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "q38", "38. $question", array(null=>"", "a"=>"a. orange/orange", "b"=>"b. musk/musc", "c"=>"c. cola/Coca-Cola", "d"=>"d. natural gas/gaz naturel", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q39", "39. $question", array(null=>"", "a"=>"a. lime/vanille", "b"=>"b. rose/rose", "c"=>"c. mint/menthe", "d"=>"d. bubble gum/chewing gum", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "q40", "40. $question", array(null=>"", "a"=>"a. peanut/cacahuetes", "b"=>"b. lemon/citron", "c"=>"c. apple/pomme", "d"=>"d. root beer/pneu", "not_answered"=>"Not Answered"));

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", "total_score", "<b>Total score:</b>");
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

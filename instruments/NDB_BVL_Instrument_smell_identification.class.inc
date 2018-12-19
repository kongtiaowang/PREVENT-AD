<?php

class NDB_BVL_Instrument_smell_identification extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $scoreOptions = array(null=>"", "0"=>"0", "1"=>"1", "not_answered"=>"Not Answered");

    var $scoreLabels = array(
        "part1_score",
        "part2_score",
        "part3_score",
        "part4_score",
        "ccsit_bsit",
        "bsit_a",
        "bsit_a_new",
        "bsit_b",
        "total_score",
        "total_answered",
        "total_score_answered",
        "diagnosis"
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

	function setup($commentID = NULL, $page = NULL){

		$this->formType="XIN";
		$this->form = new LorisForm('test_form');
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
		$this->_requiredElements = array('Examiner', 'test_done');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'comments', 'part1_score', 'part2_score', 'part3_score', 'part4_score', 'ccsit_bsit', 'bsit_a', 'bsit_a_new', 'bsit_b', 'total_score','total_answered','total_score_answered','diagnosis');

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
		if(preg_match("/smell_identification(_page[0-9]+)/",$this->page,$matches)){
			call_user_func(array($this, $matches[1]));
		} else {
			$this->_main();
		}

		$this->form->addElement("static", null, "<script src='/smell_identification_helper.js'></script>");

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

	}


	function _page1(){

        $this->form->addElement('header', 'instrument_title', "The Smell Identification Test");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "test_done", "Was this test done at this visit?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->addTextAreaElement("test_done_no_reason", $this->indent . "If no, specify reason:", array("test_done{@}=={@}no"), "Required if test not done");
        $this->form->addElement("select", "test_language", "Was this test done in English or French?", array(null=>"", "english"=>"English", "french"=>"French", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("test_language", array("test_done{@}!={@}no"), "Required if test was done");

        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("static", null, "These two 'perceive weak odor' questions are for Follow Up 24/36/48/60/72/84/96:");
        $this->form->addElement("select", "perceive_weak_normal", "According to you, how is your ability to perceive weak odors compared to normal?", array(null=>"", "no_ability"=>"no ability", "worse_than_normal"=>"worse than normal", "normal"=>"normal", "better_than_normal"=>"better than normal", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "perceive_weak_2yrs_ago", "According to you, how is your ability to perceive weak odors comparatively to two years ago (start of study)?", array(null=>"", "much_better_now"=>"much better now", "better_now"=>"better now", "about_the_same"=>"about the same", "worse_now"=>"worse now", "much_more_worse"=>"much more worse", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "perceive_weak_beginning", "According to you, how is your ability to perceive weak odors comparatively to the beginning of the study (N/A at baseline)?", array(null=>"", "much_better_now"=>"much better now", "better_now"=>"better now", "about_the_same"=>"about the same", "worse_now"=>"worse now", "much_more_worse"=>"much more worse", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("perceive_weak_beginning", array('perceive_weak_beginning{@}=={@}NEVER_REQUIRED'));

        $db =& Database::singleton();
        $this->sessionID = $_REQUEST['sessionID'];
        if (!empty($this->sessionID)) {
            $visit_label = $db->pselectOne("SELECT Visit_label from session where ID =:sid", array("sid"=>$this->sessionID));
            if (!($visit_label == 'PREFU24' || $visit_label == 'NAPFU24' || $visit_label == 'PREFU36' || $visit_label == 'NAPFU36' ||$visit_label == 'PREFU48' || $visit_label == 'NAPFU48' || $visit_label == 'NAPFU60' || $visit_label == 'PREFU60' || $visit_label == 'PREFU72' || $visit_label == 'PREFU84' || $visit_label == 'PREFU96' || $visit_label == 'NAPFU72' || $visit_label == 'NAPFU84' || $visit_label == 'NAPFU96')) {
                $this->XINRegisterRule("perceive_weak_normal", array('perceive_weak_normal{@}=={@}NEVER_REQUIRED'));
                $this->XINRegisterRule("perceive_weak_2yrs_ago", array('perceive_weak_2yrs_ago{@}=={@}NEVER_REQUIRED'));
            }
        }

        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("select", "smoke_now", "Do you smoke?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule("smoke_now", array("test_done{@}!={@}no"), "Required if test was done");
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

        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("select", "smoke_indoors_someone", "Have you lived with someone who smokes indoors?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "smoke_indoors_past", "If you are a past smoker, have you smoked indoors?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->form->addElement("select", "smoke_indoors_work", "Were you exposed to indoor smoking at work (restaurant, bar...)?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->addTextElement("smoke_indoors_years", $this->indent . "If yes for 2, 3 or 4, how long have been exposed to indoor smoking in years?");
        $this->XINRegisterRule("smoke_indoors_someone", array('smoke_indoors_someone{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule("smoke_indoors_past", array('smoke_indoors_past{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule("smoke_indoors_work", array('smoke_indoors_work{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule("smoke_indoors_years", array('smoke_indoors_years{@}=={@}NEVER_REQUIRED'));

        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("static", null, "Air quality survey: There are certain environmental factors that affect the quality of air you breathe negatively. Here is a list of such factors: smoke from tabacco or fireplaces or stoves, mould, volatile organic compounds from paints or varnishes or chipboard or plywood, carbon monoxide from applicances or combustion, radon, asbestos, lack of ventilation, pet dander, dust, odours, vapors and fumes.");

        $air_quality = array(null=>"", "poor"=>"Poor", "acceptable"=>"Acceptable", "good"=>"Good", "not_answered"=>"Not Answered");
        $this->form->addElement("select", "rate_indoor_quality_childhood", "How would you rate your indoor air quality exposure during your childhood?", $air_quality);
        $this->form->addElement("select", "rate_indoor_quality_20s", "How would you rate your indoor air quality exposure in your 20s?", $air_quality);
        $this->form->addElement("select", "rate_indoor_quality_40s", "How would you rate the indoor air quality exposure in your 40s?", $air_quality);
        $this->form->addElement("select", "rate_indoor_quality_now", "How would you rate your indoor air quality exposure now?", $air_quality);
        $this->XINRegisterRule("rate_indoor_quality_childhood", array('rate_indoor_quality_childhood{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule("rate_indoor_quality_20s", array('rate_indoor_quality_20s{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule("rate_indoor_quality_40s", array('rate_indoor_quality_40s{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule("rate_indoor_quality_now", array('rate_indoor_quality_now{@}=={@}NEVER_REQUIRED'));

        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("static", null, "We would like to evaluate your accumulated air quality exposure. Today, we are asking you for your previous and current postal codes.");

        $accuracy = array(null=>"", "actual"=>"Actual", "guess"=>"Guess");
        for ($i = 1; $i < 8; $i++) {
            $this->addTextElement("exposure_year_{$i}", "Year {$i}: ");
            $this->addTextElement("exposure_postal_{$i}", "Postal code {$i}: ");
            $this->addTextElement("exposure_place_{$i}", "Place {$i}: ");
            $this->form->addElement("select", "exposure_accuracy_{$i}", "Accuracy {$i}: ", $accuracy);
            $this->XINRegisterRule("exposure_year_{$i}", array("exposure_year_{$i}{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("exposure_postal_{$i}", array("exposure_postal_{$i}{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("exposure_place_{$i}", array("exposure_place_{$i}{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("exposure_accuracy_{$i}", array("exposure_accuracy_{$i}{@}=={@}NEVER_REQUIRED"));
        }

        $this->form->addElement("static", null, "</br>");

        $question = "This odor smells most like: ";
        $this->form->addElement('header', null, "Part 1");
        $this->form->addElement("static", null, "</br>");

	$this->form->addElement("select", "q1", "1. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q2", "2. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q3", "3. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q4", "4. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q5", "5. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q6", "6. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q7", "7. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q8", "8. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q9", "9. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q10", "10. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("static", "part1_score", "<b>Part 1 Total Score: </b>");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement('header', null, "Part 2");
        $this->form->addElement("static", null, "</br>");

	$this->form->addElement("select", "q11", "11. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q12", "12. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q13", "13. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q14", "14. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q15", "15. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q16", "16. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q17", "17. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q18", "18. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q19", "19. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q20", "20. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("static", "part2_score", "<b>Part 2 Total Score: </b>");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement('header', null, "Part 3");
        $this->form->addElement("static", null, "</br>");

	$this->form->addElement("select", "q21", "21. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q22", "22. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q23", "23. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q24", "24. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q25", "25. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q26", "26. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q27", "27. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q28", "28. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q29", "29. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q30", "30. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("static", "part3_score", "<b>Part 3 Total Score: </b>");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement('header', null, "Part 4");
        $this->form->addElement("static", null, "</br>");

	$this->form->addElement("select", "q31", "31. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q32", "32. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q33", "33. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q34", "34. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q35", "35. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q36", "36. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q37", "37. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q38", "38. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q39", "39. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("select", "q40", "40. $question", array(null=>"", "a"=>"a", "b"=>"b", "c"=>"c", "d"=>"d", "not_answered"=>"Not Answered"));
	$this->form->addElement("static", "part4_score", "<b>Part 4 Total Score: </b>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");

        $questions = array();
        for ($i=1; $i<41; $i++) {
            array_push($questions, "q$i");
        }

        foreach ($questions as $q) {
            $this->XINRegisterRule($q, array("test_done{@}!={@}no"), "Required if test was done");
        }

        $this->addTextAreaElement("comments", "Comments:");
        $this->XINRegisterRule("comments", array('comments{@}=={@}NEVER_REQUIRED'));
        $this->addTextAreaElement("question_order", "Question order:", array("test_done{@}!={@}no"), "Required if test was done");
        $this->form->addElement("static", null, "</br>");

	$this->form->addElement("static", "ccsit_bsit", "<b>CCSIT/BSIT score:</b>");
	$this->form->addElement("static", "bsit_a", "<b>BSIT version A score:</b>");
	$this->form->addElement("static", "bsit_a_new", "<b>BSIT version A new score:</b>");
	$this->form->addElement("static", "bsit_b", "<b>BSIT version B score:</b>");
	$this->form->addElement("static", "total_score", "<b>Total score:</b>");
        $this->form->addElement("static", "total_answered", "<b>Total answered:</b>");
        $this->form->addElement("static", "total_score_answered", "<b>Total score answered:</b>");
	$this->form->addElement("static", "diagnosis", "<b>Olfactory diagnosis:</b>");
	$this->form->addElement("static", null, "</br>");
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


        function score()
        {

//       if($this->_determineDataEntryCompletionStatus() == "Incomplete")
//              return;

        //null scores
        $this->_nullScores($this->scoreLabels);

        //get the saved scores
        $db =& Database::singleton();

        $part1 = array('q1', 'q2', 'q3', 'q4', 'q5', 'q6', 'q7', 'q8', 'q9', 'q10');
        $part2 = array('q11', 'q12', 'q13', 'q14', 'q15', 'q16', 'q17', 'q18', 'q19', 'q20');
        $part3 = array('q21', 'q22', 'q23', 'q24', 'q25', 'q26', 'q27', 'q28', 'q29', 'q30');
        $part4 = array('q31', 'q32', 'q33', 'q34', 'q35', 'q36', 'q37', 'q38', 'q39', 'q40');

        $ccsit_bsit = array('q7', 'q19', 'q15', 'q16', 'q36', 'q11', 'q31', 'q26', 'q39', 'q37', 'q33', 'q22');
        $bsit_a = array('q8', 'q9', 'q36', 'q21', 'q3', 'q38', 'q26', 'q33', 'q37', 'q17');
        $bsit_a_new = array('q4', 'q39', 'q8', 'q9', 'q36', 'q21', 'q3', 'q38', 'q26', 'q33', 'q37', 'q17');
        $bsit_b = array('q17', 'q13', 'q36', 'q32', 'q10', 'q39', 'q31', 'q7', 'q1', 'q8', 'q29', 'q27');

        $questions = array();
        for ($i=1; $i<41; $i++) {
            array_push($questions, "q$i");
        }

        $scores['part1_score'] = 0;
        $scores['part2_score'] = 0;
        $scores['part3_score'] = 0;
        $scores['part4_score'] = 0;
        $scores['ccsit_bsit'] = 0;
        $scores['bsit_a'] = 0;
        $scores['bsit_a_new'] = 0;
        $scores['bsit_b'] = 0;
        $total_score = 0;
        $total_answered = 0;
        $total_score_answered = 0;

        foreach ($questions as $question) {
            $question_answer = $db->pselectOne("SELECT $question FROM $this->table WHERE CommentID = '$this->commentID'", array());

            $correct_answer = $db->pselectOne("SELECT Answer from smell_identification_lookup where Question = '$question'", array());
            if ($question_answer == $correct_answer) {
                $total_score +=1;
                if (in_array($question, $part1)) {
                    $scores['part1_score'] += 1;
                }
                if (in_array($question, $part2)) {
                    $scores['part2_score'] += 1;
                }
                if (in_array($question, $part3)) {
                    $scores['part3_score'] += 1;
                }
                if (in_array($question, $part4)) {
                    $scores['part4_score'] += 1;
                }
                if (in_array($question, $ccsit_bsit)) {
                    $scores['ccsit_bsit'] += 1;
                }
                if (in_array($question, $bsit_a)) {
                    $scores['bsit_a'] += 1;
                }
                if (in_array($question, $bsit_a_new)) {
                    $scores['bsit_a_new'] += 1;
                }
                if (in_array($question, $bsit_b)) {
                    $scores['bsit_b'] += 1;
                }
            }
        }

        $scores['total_score_answered'] = $total_score;

        foreach ($questions as $question) {
            $question_answer = $db->pselectOne("SELECT $question FROM $this->table WHERE CommentID = '$this->commentID'", array());

            if ($question_answer == 'not_answered') {
                $total_answered += 1;
                $total_score = null;
                if (in_array($question, $part1)) {
                    $scores['part1_score'] = null;
                }
                if (in_array($question, $part2)) {
                    $scores['part2_score'] = null;
                }
                if (in_array($question, $part3)) {
                    $scores['part3_score'] = null;
                }
                if (in_array($question, $part4)) {
                    $scores['part4_score'] = null;
                }
                if (in_array($question, $ccsit_bsit)) {
                    $scores['ccsit_bsit'] = null;
                }
                if (in_array($question, $bsit_a)) {
                    $scores['bsit_a'] = null;
                }
                if (in_array($question, $bsit_a_new)) {
                    $scores['bsit_a_new'] = null;
                }
                if (in_array($question, $bsit_b)) {
                    $scores['bsit_b'] = null;
                }
            }
        }

        $scores['total_answered'] = 40 - $total_answered;

        $test_done = $db->pselectOne("SELECT test_done from $this->table WHERE CommentID=:cid", array("cid"=>$this->getCommentID()));
        $scores['total_score'] = $total_score;
        if ($test_done == 'no') {
            $scores['part1_score'] = NULL;
            $scores['part2_score'] = NULL;
            $scores['part3_score'] = NULL;
            $scores['part4_score'] = NULL;
            $scores['ccsit_bsit']  = NULL;
            $scores['bsit_a']  = NULL;
            $scores['bsit_a_new']  = NULL;
            $scores['bsit_b']  = NULL;
            $scores['total_score'] = NULL;
            $scores['total_answered'] = NULL;
            $scores['total_score_answered'] = NULL;
            $scores['diagnosis'] = NULL;
        }

	    //get candidate gender
        $timepoint =& TimePoint::singleton($this->getSessionID());
        $candidate =& Candidate::singleton($timepoint->getCandID());
        $candID = $candidate->getCandID();
        $gender = $db->pselectOne("SELECT gender from candidate where CandID=:cid", array("cid"=>$candID));

        if ($total_score != null) {
            if ($total_score  >= 0 && $total_score <= 5 && $test_done != 'no')  {
                $scores['diagnosis'] = 'Probable Malingering';
            }
            if ($total_score  >= 6 && $total_score <= 18) {
                $scores['diagnosis'] = 'Total Anosmia';
            }
            if ($total_score  >= 19 && $total_score <= 25) {
                $scores['diagnosis'] = 'Severe Microsmia';
            }
            if ($total_score  >= 26 && $total_score <= 29 && $gender == 'Male') {
                $scores['diagnosis'] = 'Moderate Microsmia';
            }
            if ($total_score  >= 26 && $total_score <= 30 && $gender == 'Female') {
                $scores['diagnosis'] = 'Moderate Microsmia';
            }
            if ($total_score  >= 30 && $total_score <= 33 && $gender == 'Male') {
                $scores['diagnosis'] = 'Mild Microsmia';
            }
            if ($total_score  >= 31 && $total_score <= 34 && $gender == 'Female') {
                $scores['diagnosis'] = 'Mild Microsmia';
            }
            if ($total_score  >= 34 && $total_score <= 40 && $gender == 'Male') {
                $scores['diagnosis'] = 'Normosmia';
            }
            if ($total_score  >= 35 && $total_score <= 40 && $gender == 'Female') {
                $scores['diagnosis'] = 'Normosmia';
            }
        }

        // save scores
        $resultScores = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));

        }

}
?>

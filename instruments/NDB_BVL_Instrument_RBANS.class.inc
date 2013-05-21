<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_RBANS extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $toTen = array(null=>"", "0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3", "4"=>"4", "5"=>"5", "6"=>"6", "7"=>"7", "8"=>"8", "9"=>"9", "10"=>"10", "not_answered"=>"Not Answered");
    var $toTwelve = array(null=>"", "0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3", "4"=>"4", "5"=>"5", "6"=>"6", "7"=>"7", "8"=>"8", "9"=>"9", "10"=>"10", "11"=>"11", "12"=>"12", "not_answered"=>"Not Answered");


    var $scoreLabels = array(
    );
    
    
	/*
	insert into test_names values('', 'RBANS', 'Neuropsychometric Testing', '0', '1', NULL);

	INSERT INTO instrument_subtests VALUES('', 'RBANS', 'RBANS_page1', 'Exclusionary Factors', 1);

	insert into test_battery values('', 'RBANS', '18000', '33000', 'Y', 'Visit', '1', NULL, '1');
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
		$this->testName = "RBANS";           // test_names.Test_name
		$this->table = 'RBANS';              // name of database table corresponding to instrument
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

//		$this->localDefaults = array_merge($this->localDefaults, array("index_score_header"=>"<b>Index Score</b>", "percentile_score_header"=>"<b>Percentile Score</b>"));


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
		if(ereg("RBANS(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Repeatable Battery for the Assessment of Neuropsychological Status (RBANS)");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
		// automatically adds examiner & date of administration
		$this->_addMetadataFields();
		
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
	}

	function _page1(){
		
		$this->form->addElement('header', 'instrument_title', "RBANS");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "test_done", "Was this test done at this visit?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->addTextAreaElement("test_done_no_reason", $this->indent . "If no, specify reason:", array("test_done{@}=={@}no"), "Required if test not done");

        $perc = array_combine(range(0, 100), range(0, 100));
        $percentages = array(null=>"") + $perc + array("not_answered"=>"Not Answered");
        $oneSixty = array_combine(range(0, 160), range(0, 160));
        $toOneSixty = array(null=>"") + $oneSixty + array("not_answered"=>"Not Answered");

		$this->form->addElement('static', null, "<b>Raw and Index Scores</b>");
		$this->form->addElement('static', null, "</br>");
		$this->form->addElement('static', null, "Immediate Memory</b>");
		$this->form->addElement("select", "list_learning_total_score", $this->indent . "List learning total score:", $toOneSixty);
		$this->form->addElement("select", "story_memory_total_score", $this->indent . "Story memory total score:", $toOneSixty);
		$this->form->addElement("select", "immediate_memory_score", $this->indent . "<b>Immediate memory:</b>", $toOneSixty);

		$this->form->addElement('static', null, "Visuospatial/Constructional</b>");
		$this->form->addElement("select", "figure_copy_total_score", $this->indent . "Figure copy total score:", $toOneSixty);
		$this->form->addElement("select", "line_orientation_total_score", $this->indent . "Line orientation total score:", $toOneSixty);
		$this->form->addElement("select", "visuospatial_constructional_score", $this->indent . "<b>Visuospatial/constructional:</b>", $toOneSixty);

		$this->form->addElement('static', null, "<b>Language</b>");
		$this->form->addElement("select", "picture_naming_total_score", $this->indent . "Picture naming total score:", $toOneSixty);
		$this->form->addElement("select", "semantic_fluency_total_score", $this->indent . "Semantic fluency total score:", $toOneSixty);
		$this->form->addElement("select", "language_score", $this->indent . "Language:", $toOneSixty);

		$this->form->addElement('static', null, "<b>Attention</b>");
		$this->form->addElement("select", "digit_span_total_score", $this->indent . "Digit span total score:", $toOneSixty);
		$this->form->addElement("select", "coding_total_score", $this->indent . "Coding total score:", $toOneSixty);
		$this->form->addElement("select", "attention_score", $this->indent . "Attention:", $toOneSixty);

		$this->form->addElement('static', null, "<b>Delayed Memory</b>");
		$this->form->addElement("select", "list_recall_total_score", $this->indent . "List recall total score:", $toOneSixty);
		$this->form->addElement("select", "list_recognition_total_score", $this->indent . "List recognition total score:", $toOneSixty);
		$this->form->addElement("select", "story_recall_total_score", $this->indent . "Story recall total score:", $toOneSixty);
		$this->form->addElement("select", "figure_recall_total_score", $this->indent . "Figure recall total score:", $toOneSixty);
		$this->form->addElement("select", "delayed_memory_score", $this->indent . "Delayed memory:", $toOneSixty);
		$this->form->addElement('static', null, "</br>");

		$this->form->addElement("select", "total_scale_score", $this->indent . "Total scale:", $toOneSixty);
        $this->XINRegisterRule('list_learning_total_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('story_memory_total_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('immediate_memory_score', array('test_done{@}!={@}no'), "Required if test was done");

        $this->XINRegisterRule('figure_copy_total_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('line_orientation_total_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('visuospatial_constructional_score', array('test_done{@}!={@}no'), "Required if test was done");

        $this->XINRegisterRule('picture_naming_total_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('semantic_fluency_total_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('language_score', array('test_done{@}!={@}no'), "Required if test was done");

        $this->XINRegisterRule('digit_span_total_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('coding_total_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('attention_score', array('test_done{@}!={@}no'), "Required if test was done");

        $this->XINRegisterRule('list_recall_total_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('list_recognition_total_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('story_recall_total_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('figure_recall_total_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('delayed_memory_score', array('test_done{@}!={@}no'), "Required if test was done");

        $this->XINRegisterRule('total_scale_score', array('test_done{@}!={@}no'), "Required if test was done");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>1. List Learning, 1st trial</b>");
		$this->form->addElement("select", "1_list_learning_prim_effect", $this->indent . "List learning primacy effect:", $percentages);
		$this->form->addElement("select", "1_list_learning_middle", $this->indent . "List learning middle:", $percentages);
		$this->form->addElement("select", "1_list_learning_recency", $this->indent . "List learning recency:", $percentages);
        $this->XINRegisterRule('1_list_learning_prim_effect', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('1_list_learning_middle', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('1_list_learning_recency', array('test_done{@}!={@}no'), "Required if test was done");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>1. List Learning, total</b>");
		$this->form->addElement("select", "1_list_learning_prim_effect_total", $this->indent . "List learning primacy effect:", $percentages);
		$this->form->addElement("select", "1_list_learning_middle_total", $this->indent . "List learning middle:", $percentages);
		$this->form->addElement("select", "1_list_learning_recency_total", $this->indent . "List learning recency:", $percentages);
        $this->XINRegisterRule('1_list_learning_prim_effect_total', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('1_list_learning_middle_total', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('1_list_learning_recency_total', array('test_done{@}!={@}no'), "Required if test was done");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>2. Story Memory, 1st trial</b>");
		$this->form->addElement("select", "2_story_memory_prim_effect", $this->indent . "Story memory primacy effect:", $percentages);
		$this->form->addElement("select", "2_story_memory_middle", $this->indent . "Story memory middle:", $percentages);
		$this->form->addElement("select", "2_story_memory_recency", $this->indent . "Story memory recency:", $percentages);
        $this->XINRegisterRule('2_story_memory_prim_effect', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('2_story_memory_middle', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('2_story_memory_recency', array('test_done{@}!={@}no'), "Required if test was done");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>2. Story Memory, total</b>");
		$this->form->addElement("select", "2_story_memory_prim_effect_total", $this->indent . "Story memory primacy effect:", $percentages);
		$this->form->addElement("select", "2_story_memory_middle_total", $this->indent . "Story memory middle:", $percentages);
		$this->form->addElement("select", "2_story_memory_recency_total", $this->indent . "Story memory recency:", $percentages);
        $this->XINRegisterRule('2_story_memory_prim_effect_total', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('2_story_memory_middle_total', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('2_story_memory_recency_total', array('test_done{@}!={@}no'), "Required if test was done");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>9. List Recall, total</b>");
		$this->form->addElement("select", "9_list_recall_prim_effect", $this->indent . "List recall primacy effect:", $percentages);
		$this->form->addElement("select", "9_list_recall_middle", $this->indent . "List recall middle:", $percentages);
		$this->form->addElement("select", "9_list_recall_recency", $this->indent . "List recall recency:", $percentages);
        $this->XINRegisterRule('9_list_recall_prim_effect', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('9_list_recall_middle', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('9_list_recall_recency', array('test_done{@}!={@}no'), "Required if test was done");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>10. List Recognition</b>");
		$this->form->addElement("select", "10_list_recognition_target", $this->indent . "List recognition target:", $this->toTen);
		$this->form->addElement("select", "10_list_recognition_n_target", $this->indent . "List recognition n-target:", $this->toTen);
        $this->XINRegisterRule('10_list_recognition_target', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('10_list_recognition_n_target', array('test_done{@}!={@}no'), "Required if test was done");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>11. Story Recall, total</b>");
		$this->form->addElement("select", "11_story_recall_prim_effect_total", $this->indent . "Story recall primacy effect:", $percentages);
		$this->form->addElement("select", "11_story_recall_middle_total", $this->indent . "Story recall middle:", $percentages);
		$this->form->addElement("select", "11_story_recall_recency_total", $this->indent . "Story recall recency:", $percentages);
        $this->XINRegisterRule('11_story_recall_prim_effect_total', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('11_story_recall_middle_total', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('11_story_recall_recency_total', array('test_done{@}!={@}no'), "Required if test was done");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>From working memory to long term memory</b>");
		$this->form->addElement('static', null, "<i>Specify number of words</i>");
		$this->form->addElement("select", "9_failure_recall", $this->indent . "Failure to recall (subtest 9) words repeated at least twice in the learning (subtest 1)", $this->toTen);
		$this->form->addElement("select", "10_failure_recognize", $this->indent . "Failure to recognize (subtest 10) words repeated at least twice in the learning (subtest 1)", $this->toTen);
		$this->form->addElement("select", "11_failure_recall", $this->indent . "Failure to recall (subtest 11) words repeated twice in the learning (subtest 2)", $this->toTwelve);
        $this->XINRegisterRule('9_failure_recall', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('10_failure_recognize', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('11_failure_recall', array('test_done{@}!={@}no'), "Required if test was done");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>6. Semantic Fluency Intrusions and Repetitions</b>");
		$this->form->addElement("select", "6_semantic_fluency_num_intrusions", $this->indent . "Semantic fluency # intrusions:", $percentages);
		$this->form->addElement("select", "6_semantic_fluency_num_repetitions", $this->indent . "Semantic fluency # repetitions:", $percentages);
        $this->XINRegisterRule('6_semantic_fluency_num_intrusions', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('6_semantic_fluency_num_repetitions', array('test_done{@}!={@}no'), "Required if test was done");
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>Total from verbal memory subtests (1, 2, 9, 11) Intrusions and Repetitions</b>");
		$this->form->addElement("select", "total_verbal_num_intrusions", $this->indent . "Total verbal # intrusions:", $percentages);
		$this->form->addElement("select", "total_verbal_num_repetitions", $this->indent . "Total verbal # repetitions:", $percentages);
        $this->XINRegisterRule('total_verbal_num_intrusions', array('test_done{@}!={@}no'), "Required if test was done");
        $this->XINRegisterRule('total_verbal_num_repetitions', array('test_done{@}!={@}no'), "Required if test was done");
        $this->form->addElement("static", null, "</br>");
		$this->addTextAreaElement("observations", "<b>Observations:</b>", array("observations{@}=={@}NEVER_REQUIRED"));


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

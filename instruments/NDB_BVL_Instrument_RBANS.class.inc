<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_RBANS extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $toTen = array(null=>"", "0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3", "4"=>"4", "5"=>"5", "6"=>"6", "7"=>"7", "8"=>"8", "9"=>"9", "10"=>"10", "not_answered"=>"Not Answered");
    var $toTwelve = array(null=>"", "0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3", "4"=>"4", "5"=>"5", "6"=>"6", "7"=>"7", "8"=>"8", "9"=>"9", "10"=>"10", "11"=>"11", "12"=>"12", "not_answered"=>"Not Answered");


    var $scoreLabels = array(
   /* "visuospatial_score",
    "naming_score",
    "attention_numbers_score",
    "attention_letters_score",
    "attention_subtractions_score",
    "language_repeat_score", 
    "language_fluency_score",
    "abstraction_score",
    "delayed_recall_score",
    "orientation_score",
    "total_score"*/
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
		$this->_requiredElements = array('Examiner', 'education');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate'); //, 'visuospatial_score', 'naming_score', 'attention_numbers_score', 'attention_letters_score', 'attention_subtractions_score', 'language_repeat_score', 'language_fluency_score', 'abstraction_score', 'delayed_recall_score', 'orientation_score', 'total_score');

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
/*
        $this->form->addElement("static", null, "<b>Index Scores</b>");
        $group[] =&$this->form->createElement("static", "index_score_header");
       // $group[] =&$this->form->createElement("static", "percentile_score_header");
        $group[] =&$this->form->createElement("static", null, "</br>");
        $this->form->addGroup($group, "score_headers", "", $this->_GUIDelimiter, false);
        unset($group);

  //      $this->form->addElement("static", null, "<b>Immediate Memory</b>");
        $group[] =&$this->form->createElement("select", "imm_memory_index_score", "Index score", $this->scoreOptions);
      //  $group[] =&$this->form->createElement("select", "imm_memory_percentile_score", "Percentile score", $this->scoreOptions);
        $this->form->addGroup($group, "imm_memory", $this->indent . "Immediate Memory", $this->_GUIDelimiter, false);
        unset($group);

 //       $this->form->addElement("static", null, "<b>Visuospatial/Constructional</b>");
        $group[] =&$this->form->createElement("select", "vis_cons_index_score", "Index score", $this->scoreOptions);
      //  $group[] =&$this->form->createElement("select", "vis_cons_percentile_score", "Percentile score", $this->scoreOptions);
        $this->form->addGroup($group, "vis_cons", $this->indent . "Visuospatial/Constructional", $this->_GUIDelimiter, false);
        unset($group);

  //      $this->form->addElement("static", null, "<b>Language</b>");
        $group[] =&$this->form->createElement("select", "language_index_score", "Index score", $this->scoreOptions);
      //  $group[] =&$this->form->createElement("select", "language_percentile_score", "Percentile score", $this->scoreOptions);
        $this->form->addGroup($group, "language", $this->indent . "Language", $this->_GUIDelimiter, false);
        unset($group);

     //   $this->form->addElement("static", null, "<b>Attention</b>");
        $group[] =&$this->form->createElement("select", "attention_index_score", "Index score", $this->scoreOptions);
      //  $group[] =&$this->form->createElement("select", "attention_percentile_score", "Percentile score", $this->scoreOptions);
        $this->form->addGroup($group, "attention", $this->indent . "Attention", $this->_GUIDelimiter, false);
        unset($group);

   //     $this->form->addElement("static", null, "<b>Delayed Memory</b>");
        $group[] =&$this->form->createElement("select", "delayed_mem_index_score", "Index score", $this->scoreOptions);
       // $group[] =&$this->form->createElement("select", "delayed_mem_percentile_score", "Percentile score", $this->scoreOptions);
        $this->form->addGroup($group, "delayed_mem", $this->indent . "Delayed Memory", $this->_GUIDelimiter, false);
        unset($group);
        $this->form->addElement("static", null, "</br>");
*/
        $perc = array_combine(range(0, 100), range(0, 100));
        $percentages = array(null=>"") + $perc + array("not_answered"=>"Not Answered");

		$this->form->addElement('static', null, "<b>1. List Learning, 1st trial</b>");
		$this->form->addElement("select", "1_list_learning_prim_effect", $this->indent . "List learning primacy effect:", $percentages);
		$this->form->addElement("select", "1_list_learning_middle", $this->indent . "List learning middle:", $percentages);
		$this->form->addElement("select", "1_list_learning_recency", $this->indent . "List learning recency:", $percentages);
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>1. List Learning, total</b>");
		$this->form->addElement("select", "1_list_learning_prim_effect_total", $this->indent . "List learning primacy effect:", $percentages);
		$this->form->addElement("select", "1_list_learning_middle_total", $this->indent . "List learning middle:", $percentages);
		$this->form->addElement("select", "1_list_learning_recency_total", $this->indent . "List learning recency:", $percentages);
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>2. Story Memory, 1st trial</b>");
		$this->form->addElement("select", "2_story_memory_prim_effect", $this->indent . "Story memory primacy effect:", $percentages);
		$this->form->addElement("select", "2_story_memory_middle", $this->indent . "Story memory middle:", $percentages);
		$this->form->addElement("select", "2_story_memory_recency", $this->indent . "Story memory recency:", $percentages);
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>2. Story Memory, total</b>");
		$this->form->addElement("select", "2_story_memory_prim_effect_total", $this->indent . "Story memory primacy effect:", $percentages);
		$this->form->addElement("select", "2_story_memory_middle_total", $this->indent . "Story memory middle:", $percentages);
		$this->form->addElement("select", "2_story_memory_recency_total", $this->indent . "Story memory recency:", $percentages);
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>9. List Recall, total</b>");
		$this->form->addElement("select", "9_list_recall_prim_effect", $this->indent . "List recall primacy effect:", $percentages);
		$this->form->addElement("select", "9_list_recall_middle", $this->indent . "List recall middle:", $percentages);
		$this->form->addElement("select", "9_list_recall_recency", $this->indent . "List recall recency:", $percentages);
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>10. List Recognition</b>");
		$this->form->addElement("select", "10_list_recognition_target", $this->indent . "List recognition target:", $this->toTen);
		$this->form->addElement("select", "10_list_recognition_n_target", $this->indent . "List recognition n-target:", $this->toTen);
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>11. Story Recall, total</b>");
		$this->form->addElement("select", "11_story_recall_prim_effect_total", $this->indent . "Story recall primacy effect:", $percentages);
		$this->form->addElement("select", "11_story_recall_middle_total", $this->indent . "Story recall middle:", $percentages);
		$this->form->addElement("select", "11_story_recall_recency_total", $this->indent . "Story recall recency:", $percentages);
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>From working memory to long term memory</b>");
		$this->form->addElement('static', null, "<i>Specify number of words</i>");
		$this->form->addElement("select", "9_failure_recall", $this->indent . "Failure to recall (subtest 9) words repeated at least twice in the learning (subtest 1)", $this->toTen);
		$this->form->addElement("select", "10_failure_recognize", $this->indent . "Failure to recognize (subtest 10) words repeated at least twice in the learning (subtest 1)", $this->toTen);
		$this->form->addElement("select", "11_failure_recall", $this->indent . "Failure to recall (subtest 11) words repeated twice in the learning (subtest 2)", $this->toTwelve);
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>6. Semantic Fluency Intrusions and Repetitions</b>");
		$this->form->addElement("select", "6_semantic_fluency_num_intrusions", $this->indent . "Semantic fluency # intrusions:", $percentages);
		$this->form->addElement("select", "6_semantic_fluency_num_repetitions", $this->indent . "Semantic fluency # repetitions:", $percentages);
        $this->form->addElement("static", null, "</br>");

		$this->form->addElement('static', null, "<b>Total from verbal memory subtests (1, 2, 9, 11) Intrusions and Repetitions</b>");
		$this->form->addElement("select", "total_verbal_num_intrusions", $this->indent . "Total verbal # intrusions:", $percentages);
		$this->form->addElement("select", "total_verbal_num_repetitions", $this->indent . "Total verbal # repetitions:", $percentages);
        $this->form->addElement("static", null, "</br>");

/*
		$this->form->addElement('static', null, "<b>12. Figure Recall</b>");
		$this->form->addElement("select", "12_figure_recall_accuracy", $this->indent . "Figure recall accuracy:", $this->scoreOptions);
		$this->form->addElement("select", "12_figure_recall_position", $this->indent . "Figure recall position:", $this->scoreOptions);
        $this->form->addElement("static", null, "</br>");


		$this->form->addElement('static', null, "<b>Discrepancy Score</b>");
//		$this->form->addElement("select", "diff_score", $this->indent . "Difference score:", $this->scoreOptions);
//		$this->form->addElement("select", "diff_sig", $this->indent . "Difference significant or non-significant:", $this->scoreOptions);
		$this->form->addElement("select", "imm_mem_vc", $this->indent . "Immediate memory vs. Visuospatial/constructional:", $this->scoreOptions);
		$this->form->addElement("select", "imm_mem_lang", $this->indent . "Immediate memory vs. Language:", $this->scoreOptions);
		$this->form->addElement("select", "imm_mem_att", $this->indent . "Immediate memory vs. Attention:", $this->scoreOptions);
		$this->form->addElement("select", "imm_mem_del_mem", $this->indent . "Immediate memory vs. Delayed memory:", $this->scoreOptions);
		$this->form->addElement("select", "vc_lang", $this->indent . "Visuospatial/constructional vs. Language:", $this->scoreOptions);
		$this->form->addElement("select", "vc_att", $this->indent . "Visuospatial/constructional vs. Attention:", $this->scoreOptions);
		$this->form->addElement("select", "vc_del_mem", $this->indent . "Visuospatial/constructional vs. Delayed memory:", $this->scoreOptions);
		$this->form->addElement("select", "lang_att", $this->indent . "Language vs. Attention:", $this->scoreOptions);
		$this->form->addElement("select", "lang_del_mem", $this->indent . "Language vs. Delayed memory:", $this->scoreOptions);
		$this->form->addElement("select", "att_del_mem", $this->indent . "Attention vs. Delayed memory:", $this->scoreOptions);
        $this->form->addElement("static", null, "</br>");
*/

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

/*
	function countScores($record)
	{
                $s = 0;
                foreach($record as $field=>$value){
                        if ($value == '1') 
                                $s++;
                }
                return $s;
	}

	function countSubtractions($record)
	{
		$s = 0;
		if ($this->countScores($record) >= '4')
			$s = 3;
		elseif ($this->countScores($record) >= '2' && $this->countScores($record) <= '3')
			$s = 2;
		elseif ($this->countScores($record) == '1')
			$s++; 

		return $s;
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

        $query_visuospatial = "SELECT 1_trace, 2_cube, 3_clock_contour, 3_clock_numbers, 3_clock_hands FROM $this->table WHERE CommentID = '$this->commentID'";
        $record_visuospatial = array();
        $db->selectRow($query_visuospatial, $record_visuospatial);
        if (PEAR::isError($record_visuospatial)) {
                return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $query_naming = "SELECT 4_lion, 5_rhino, 6_camel FROM $this->table WHERE CommentID = '$this->commentID'";
        $record_naming = array();
        $db->selectRow($query_naming, $record_naming);
        if (PEAR::isError($record_naming)) {
                return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $query_attention_numbers = "SELECT 8_numbers_forward, 9_numbers_backward FROM $this->table WHERE CommentID = '$this->commentID'";
        $record_attention_numbers = array();
        $db->selectRow($query_attention_numbers, $record_attention_numbers);
        if (PEAR::isError($record_attention_numbers)) {
                return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $query_attention_letters = "SELECT 10_letters FROM $this->table WHERE CommentID = '$this->commentID'";
        $record_attention_letters = array();
        $db->selectRow($query_attention_letters, $record_attention_letters);
        if (PEAR::isError($record_attention_letters)) {
                return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $query_subtractions = "SELECT 11_subtraction_93, 11_subtraction_86, 11_subtraction_79, 11_subtraction_72, 11_subtraction_65 FROM $this->table WHERE CommentID = '$this->commentID'";
        $record_subtractions = array();
        $db->selectRow($query_subtractions, $record_subtractions);
        if (PEAR::isError($record_subtractions)) {
                return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $query_language_repeat = "SELECT 12_repeat_1, 12_repeat_2 FROM $this->table WHERE CommentID = '$this->commentID'";
        $record_language_repeat = array();
        $db->selectRow($query_language_repeat, $record_language_repeat);
        if (PEAR::isError($record_language_repeat)) {
                return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $query_language_fluency = "SELECT 13_fluency FROM $this->table WHERE CommentID = '$this->commentID'";
        $record_language_fluency = array();
        $db->selectRow($query_language_fluency, $record_language_fluency);
        if (PEAR::isError($record_language_fluency)) {
                return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $query_abstraction = "SELECT 14_similarity_train_bicycle, 14_similarity_watch_ruler FROM $this->table WHERE CommentID = '$this->commentID'";
        $record_abstraction = array();
        $db->selectRow($query_abstraction, $record_abstraction);
        if (PEAR::isError($record_abstraction)) {
                return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $query_delayed_recall = "SELECT 15_face, 15_velvet, 15_church, 15_daisy, 15_red FROM $this->table WHERE CommentID = '$this->commentID'";
        $record_delayed_recall = array();
        $db->selectRow($query_delayed_recall, $record_delayed_recall);
        if (PEAR::isError($record_delayed_recall)) {
                return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $query_orientation = "SELECT 16_date, 16_month, 16_year, 16_day, 16_place, 16_city FROM $this->table WHERE CommentID = '$this->commentID'";
        $record_orientation = array();
        $db->selectRow($query_orientation, $record_orientation);
        if (PEAR::isError($record_orientation)) {
                return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

	$education = $db->selectOne("SELECT education from RBANS where CommentID = '$this->commentID'"); 

        $scores["visuospatial_score"] = $this->countScores($record_visuospatial); 
        $scores["naming_score"] = $this->countScores($record_naming); 
        $scores["attention_numbers_score"] = $this->countScores($record_attention_numbers);
        $scores["attention_letters_score"] = $this->countScores($record_attention_letters);
        $scores["attention_subtractions_score"] = $this->countSubtractions($record_subtractions);
        $scores["language_repeat_score"] = $this->countScores($record_language_repeat);
        $scores["language_fluency_score"] = $this->countScores($record_language_fluency);
        $scores["abstraction_score"] = $this->countScores($record_abstraction);
        $scores["delayed_recall_score"] = $this->countScores($record_delayed_recall);
        $scores["orientation_score"] = $this->countScores($record_orientation);
        $scores["total_score"] =  $scores["visuospatial_score"] + $scores["naming_score"] + $scores["attention_numbers_score"] + $scores["attention_letters_score"] + $scores["attention_subtractions_score"] + $scores["language_repeat_score"] + $scores["language_fluency_score"] + $scores["abstraction_score"] + $scores["delayed_recall_score"] + $scores["orientation_score"]; 
	
	if ($education <= '12' && $scores["total_score"] < 30)
		$scores["total_score"] += 1;


        // save scores
        $resultScores = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));
        if($db->isError($resultScores)) {
                return PEAR::raiseError("Could not save total score: ". $resultScores->getMessage());
                }
        }
*/
}
?>

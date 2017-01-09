<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_MOCA extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $scoreOptions = array(null=>"", "0"=>"0", "1"=>"1", "not_answered"=>"Not Answered");
    var $education;

    var $scoreLabels = array(
    "visuospatial_score",
    "naming_score",
    "attention_numbers_score",
    "attention_letters_score",
    "attention_subtractions_score",
    "attention_total_score", 
    "language_repeat_score", 
    "language_fluency_score",
    "language_total_score", 
    "abstraction_score",
    "delayed_recall_score",
    "orientation_score",
    "total_score"
    );
    
    
	/*
	insert into test_names values('', 'MOCA', 'Neuropsychometric Testing', '0', '1', NULL);

	INSERT INTO instrument_subtests VALUES('', 'MOCA', 'MOCA_page1', 'Exclusionary Factors', 1);

	insert into test_battery values('', 'MOCA', '18000', '33000', 'Y', 'Visit', '1', NULL, '1');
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
		$this->testName = "MOCA";           // test_names.Test_name
		$this->table = 'MOCA';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_trace');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', "7_memory", "15_recall_comments", 'visuospatial_score', 'naming_score', 'attention_numbers_score', 'attention_letters_score', 'attention_subtractions_score', 'attention_total_score', 'language_repeat_score', 'language_fluency_score', 'language_total_score', 'abstraction_score', 'delayed_recall_score', 'orientation_score', 'total_score');
		
		// setup the form
		$this->_setupForm();

                // pre populate education years from general information
                $this->pre_populate_education_years();

	}

	/**
    * method to build the HTML_Quickform object into a paged form
    *
    * @return void
    * @access private
    */
	function _setupForm(){
		if(ereg("MOCA(_page[0-9]+)",$this->page,$matches)){
			call_user_method($matches[1], &$this);
		} else {
			$this->_main();
		}

		//Defines the call back function for HTML Quickform to use when validating the form.
		$this->form->addFormRule(array(&$this,'XINValidate'));
	}

	function pre_populate_education_years() {
		$db =& Database::singleton();
		$candid = $_REQUEST['candID'];
		$sessionID = $db->pselectOne("SELECT ID FROM session WHERE CandID=:cid AND visit_label='PREEL00'",array('cid'=>$candid));
	 	$general_information_commentID = $db->pselectOne("SELECT CommentID from flag where test_name = 'general_information' and sessionID=:sid and commentid not like 'DDE%'",array('sid'=>$sessionID));
		$this->education = $db->pselectOne("SELECT 4_education from general_information where CommentID =:cid",array("cid"=>$general_information_commentID));
                return is_numeric($this->education);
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
		$this->form->addElement('header', 'instrument_title', "Montreal Cognitive Assessment (MOCA)");

        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
		// automatically adds examiner & date of administration
		$this->_addMetadataFields();
		
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
	}

        function _page1(){

            $this->form->addElement('header', 'instrument_title', "MOCA Language/Version Selection");
            $this->form->addElement("static", null, "</br>");

            $languages = array(null=>"","English"=>"English","French"=>"French","not_answered"=>"Not Answered");
            $this->form->addElement("select", "language", "Language:", $languages);
            $versions = array(null=>"","7.1"=>"7.1","7.2"=>"7.2","not_answered"=>"Not Answered");
            $this->form->addElement("select", "version", "Version:", $versions);

        }

	function _page2(){
		
		$this->form->addElement('header', 'instrument_title', "MOCA");
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
		//$this->addNumericElement("education", "Participant education (years):");
		//pre-populate education years from General Information
		if (!$this->pre_populate_education_years())
                                $this->form->addElement("static", null, "<b>*** Warning! *** <br>Years of education in General Information appears to be missing! Scoring on the MOCA may not be accurate.<br>Unless the years of education was 'Not Answered', the General Information data entry should be done before proceeding with the MOCA.</b><br><br>");
		$this->form->addElement("static", null, "Participant education (years pre-populated from General Information): " . $this->indent . $this->education);

		$this->form->addElement('header', null, "Visuospatial/Executive");
		$this->form->addElement("select", "1_trace", "1. Trace", $this->scoreOptions);
		$this->form->addElement("select", "2_cube", "2. Cube", $this->scoreOptions);
		$this->form->addElement("static", null, "3. Clock");
		$this->form->addElement("select", "3_clock_contour", $this->indent . "Contour", $this->scoreOptions);
		$this->form->addElement("select", "3_clock_numbers", $this->indent . "Numbers", $this->scoreOptions);
		$this->form->addElement("select", "3_clock_hands", $this->indent . "Hands", $this->scoreOptions);
		$this->form->addElement("static", "visuospatial_score", $this->indent . "<b>Total x/5</b>");

		$this->form->addElement('header', null, "Naming");
		$this->form->addElement("select", "4_lion", "4. Lion", $this->scoreOptions);
		$this->form->addElement("select", "5_rhino", "5. Rhino", $this->scoreOptions);
		$this->form->addElement("select", "6_camel", "6. Camel", $this->scoreOptions);
		$this->form->addElement("static", "naming_score", $this->indent . "<b>Total x/3</b>");

		$this->form->addElement('header', null, "Memory");
		$this->addTextAreaElement("7_memory", "7. FACE VELVET CHURCH DAISY RED (insert comments if necessary:)", array("7_memory{@}=={@}NEVER_REQUIRED"));

		$this->form->addElement('header', null, "Attention");
		$this->form->addElement("select", "8_numbers_forward", "8. 2 1 8 5 4", $this->scoreOptions);
		$this->form->addElement("select", "9_numbers_backward", "9. 7 4 2", $this->scoreOptions);
		$this->form->addElement("static", "attention_numbers_score", $this->indent . "<b>Total x/2</b>");
		$this->form->addElement("select", "10_letters", "10. F B A C M N A A J K L B A F A K D E A A A J A M O F A A B", $this->scoreOptions);
		$this->form->addElement("static", "attention_letters_score", $this->indent . "<b>Total x/1</b>");
		$this->form->addElement("static", null, "11. Subtractions starting at 100:");
		$this->form->addElement("select", "11_subtraction_93", $this->indent . "93", $this->scoreOptions);
		$this->form->addElement("select", "11_subtraction_86", $this->indent . "86", $this->scoreOptions);
		$this->form->addElement("select", "11_subtraction_79", $this->indent . "79", $this->scoreOptions);
		$this->form->addElement("select", "11_subtraction_72", $this->indent . "72", $this->scoreOptions);
		$this->form->addElement("select", "11_subtraction_65", $this->indent . "65", $this->scoreOptions);
		$this->form->addElement("static", "attention_subtractions_score", $this->indent . "<b>Total x/3</b>");
		$this->form->addElement("static", "attention_total_score", $this->indent . "<b>Total x/6</b>");

		$this->form->addElement('header', null, "Language");
		$this->form->addElement("static", null, "12. Repeat:");
		$this->form->addElement("select", "12_repeat_1", $this->indent . "I only know that John is the one to help today.", $this->scoreOptions);
		$this->form->addElement("select", "12_repeat_2", $this->indent . "The cat always hid under the couch when dogs were in the room.", $this->scoreOptions);
		$this->form->addElement("static", "language_repeat_score", $this->indent . "<b>Total x/2</b>");
		$this->form->addElement("select", "13_fluency", "13. Maximum number of words in 1 min that begin with the letter F:", $this->scoreOptions);
		$this->form->addElement("static", null, $this->indent . "<i>N >= 11</i>");
		$this->form->addElement("static", "language_fluency_score", $this->indent . "<b>Total x/1</b>");
		$this->form->addElement("static", "language_total_score", $this->indent . "<b>Total x/3</b>");

		$this->form->addElement('header', null, "Abstraction");
		$this->form->addElement("static", null, "14. Similarity");
		$this->form->addElement("select", "14_similarity_train_bicycle", $this->indent . "Train-bicycle:", $this->scoreOptions);
		$this->form->addElement("select", "14_similarity_watch_ruler", $this->indent . "Watch-ruler:", $this->scoreOptions);
		$this->form->addElement("static", "abstraction_score", $this->indent . "<b>Total x/2</b>");

		$this->form->addElement('header', null, "Delayed recall");
		$this->form->addElement("static", null, "15. Recall - no cue");
		$this->form->addElement("select", "15_face", $this->indent . "FACE", $this->scoreOptions);
		$this->form->addElement("select", "15_velvet", $this->indent . "VELVET", $this->scoreOptions);
		$this->form->addElement("select", "15_church", $this->indent . "CHURCH", $this->scoreOptions);
		$this->form->addElement("select", "15_daisy", $this->indent . "DAISY", $this->scoreOptions);
		$this->form->addElement("select", "15_red", $this->indent . "RED", $this->scoreOptions);
		$this->addTextAreaElement("15_recall_comments", $this->indent . "Comments:", array("15_recall_comments{@}=={@}NEVER_REQUIRED"));
		$this->form->addElement("static", "delayed_recall_score", $this->indent . "<b>Total x/5</b>");

		$this->form->addElement('header', null, "Orientation");
		$this->form->addElement("static", null, "16. ");
		$this->form->addElement("select", "16_date", $this->indent . "Date:", $this->scoreOptions);
		$this->form->addElement("select", "16_month", $this->indent . "Month:", $this->scoreOptions);
		$this->form->addElement("select", "16_year", $this->indent . "Year:", $this->scoreOptions);
		$this->form->addElement("select", "16_day", $this->indent . "Day:", $this->scoreOptions);
		$this->form->addElement("select", "16_place", $this->indent . "Place:", $this->scoreOptions);
		$this->form->addElement("select", "16_city", $this->indent . "City:", $this->scoreOptions);
		$this->form->addElement("static", "orientation_score", $this->indent . "<b>Total x/6</b>");
        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("static", "total_score", $this->indent . "<b>Total:</b>");
        	$this->form->addElement("static", null, $this->indent . "<i>Added 1pt if education <= 12yrs</i>");
        	$this->form->addElement("static", null, $this->indent . "<i>Normal: >= 26/30</i>");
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

//$education is no longer asked, it is now retrieved from General Information(see code above)
	//$education = $db->selectOne("SELECT education from MOCA where CommentID = '$this->commentID'");

        $scores["visuospatial_score"] = $this->countScores($record_visuospatial); 
        $scores["naming_score"] = $this->countScores($record_naming); 
        $scores["attention_numbers_score"] = $this->countScores($record_attention_numbers);
        $scores["attention_letters_score"] = $this->countScores($record_attention_letters);
        $scores["attention_subtractions_score"] = $this->countSubtractions($record_subtractions);
        $scores["attention_total_score"] = $scores["attention_numbers_score"] + $scores["attention_letters_score"] + $scores["attention_subtractions_score"];
        $scores["language_repeat_score"] = $this->countScores($record_language_repeat);
        $scores["language_fluency_score"] = $this->countScores($record_language_fluency);
        $scores["language_total_score"] = $scores["language_repeat_score"] + $scores["language_fluency_score"]; 
        $scores["abstraction_score"] = $this->countScores($record_abstraction);
        $scores["delayed_recall_score"] = $this->countScores($record_delayed_recall);
        $scores["orientation_score"] = $this->countScores($record_orientation);
        $scores["total_score"] =  $scores["visuospatial_score"] + $scores["naming_score"] + $scores["attention_numbers_score"] + $scores["attention_letters_score"] + $scores["attention_subtractions_score"] + $scores["language_repeat_score"] + $scores["language_fluency_score"] + $scores["abstraction_score"] + $scores["delayed_recall_score"] + $scores["orientation_score"]; 
	
	if ($this->education <= '12' && $scores["total_score"] < 30)
		$scores["total_score"] += 1;


        // save scores
        $resultScores = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));
        if($db->isError($resultScores)) {
                return PEAR::raiseError("Could not save total score: ". $resultScores->getMessage());
                }
        }

}
?>

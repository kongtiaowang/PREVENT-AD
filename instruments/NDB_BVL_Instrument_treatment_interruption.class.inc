<?php
require_once('RequiredIf.inc');

class NDB_BVL_Instrument_treatment_interruption extends NDB_BVL_Instrument
{
    var $scoreOptions = array(null=>"", "0"=>"0", "1"=>"1", "not_answered"=>"Not Answered");

    var $scoreLabels = array(
    "visuospatial_score",
    "total_score"
    );
    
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
		$this->testName = "treatment_interruption";           // test_names.Test_name
		$this->table = 'treatment_interruption';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'Examiner', '');
		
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
		if(ereg("treatment_interruption(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Treatment Interruption");

        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
		// automatically adds examiner & date of administration
		$this->_addMetadataFields();
		
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
	}

	function _page1(){
		
		$this->form->addElement('header', 'instrument_title', "Treatment Interruption");
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");

		$this->form->addElement('header', null, "Visuospatial/Executive");
		$this->form->addElement("select", "1_trace", "1. Trace", $this->scoreOptions);
		$this->form->addElement("select", "2_cube", "2. Cube", $this->scoreOptions);
		$this->form->addElement("static", null, "3. Clock");
		$this->form->addElement("select", "3_clock_contour", $this->indent . "Contour", $this->scoreOptions);
		$this->form->addElement("select", "3_clock_numbers", $this->indent . "Numbers", $this->scoreOptions);
		$this->form->addElement("select", "3_clock_hands", $this->indent . "Hands", $this->scoreOptions);
		$this->form->addElement("static", "visuospatial_score", $this->indent . "<b>Total x/5</b>");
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

        if($this->_determineDataEntryCompletionStatus() == "Incomplete") 
                return;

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

        $scores["visuospatial_score"] = $this->countScores($record_visuospatial); 


        // save scores
        $resultScores = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));
        if($db->isError($resultScores)) {
                return PEAR::raiseError("Could not save total score: ". $resultScores->getMessage());
                }
        }

}
?>

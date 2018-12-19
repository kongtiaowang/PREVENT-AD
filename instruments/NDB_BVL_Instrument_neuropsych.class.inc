<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_neuropsych extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

	var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");

	/*
	insert into test_names values('', 'neuropsych', 'Neuropsychometric Testing', '0', '1', NULL);

	INSERT INTO instrument_subtests VALUES('', 'neuropsych', 'neuropsych_page1', 'Exclusionary Factors', 1);

	insert into test_battery values('', 'neuropsych', '18000', '33000', 'Y', 'Visit', '1', NULL, '1');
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
		$this->testName = "neuropsych";           // test_names.Test_name
		$this->table = 'neuropsych';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_moca_performed');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID');
		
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
		if(ereg("neuropsych(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Neuropsychometric Test");

        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
		// automatically adds examiner & date of administration
		$this->_addMetadataFields();
		
		$config =& NDB_Config::singleton();
 
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
/*		
        
        $this->dateOptions = array(
            'language' => 'en',
            'format'   => 'YMd',
            'minYear'  => $config->getSetting('startYear') - 91,
            'maxYear'  => $config->getSetting('endYear') - 68,
            'addEmptyOption' => true,
            'emptyOptionValue' => null
    	);
*/		

	}

	function _page1(){
		
		$this->form->addElement('header', 'instrument_title', "Neuropsychometric Test");
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");

//		$this->form->addElement("select", "1_moca_performed", "1. Was a MOCA test performed at this visit?", $this->yesNo);
		$this->addTextAreaElement("moca_result", "MOCA score:");
//		$this->form->addElement("select", "2_cdr_performed", "2. Was a CDR test performed at this visit?", $this->yesNo);
		$this->addTextAreaElement("cdr_result", "CDR score:");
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
	
}
?>

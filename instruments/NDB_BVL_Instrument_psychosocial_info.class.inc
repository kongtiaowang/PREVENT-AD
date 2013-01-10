<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_psychosocial_info extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;


    /*
       insert into test_names values('', 'psychosocial_info', 'Psychosocial Subject Information', '0', '1', NULL);

       INSERT INTO instrument_subtests VALUES('', 'psychosocial_info', 'psychosocial_info_page1', 'Psychosocial information', 1);

       insert into test_battery values('', 'psychosocial_info', '18000', '33000', 'Y', 'Visit', '1', NULL, '1');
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
        $this->testName = "psychosocial_info";           // test_names.Test_name
        $this->table = 'psychosocial_info';              // name of database table corresponding to instrument
        // data keyed by commentID
        $this->commentID = $commentID;

        //The array of dates/timestamps to convert to database dates/timestamps
        //Any HTML_Quickform date elements must be listed here
        $this->dateTimeFields=array("Date_taken");

        //The array of selects with multiple answers allowed
        //Any HTML_Quickform multiple selects must be listed here
        $this->_selectMultipleElements = array();

        // required fields for data entry completion status
        $this->_requiredElements = array('Examiner', 'retrograde_memory');
        $this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'Examiner');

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
        if(ereg("psychosocial_info(_page[0-9]+)",$this->page,$matches)){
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
        $this->form->addElement('header', 'instrument_title', "Psychosocial Subject Information");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        // automatically adds examiner & date of administration
        $this->_addMetadataFields();

    }

    function _page1(){

        $this->form->addElement('header', 'instrument_title', "Psychosocial Subject Information");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>Patient's opinion regarding:</b>");
        $this->addTextAreaElement("retrograde_memory", "Retrograde memory (childhood/young adult)");
        $this->addTextAreaElement("anterograde_memory", "Anterograde memory (new learning, episodic details from short past)");
        $this->addTextAreaElement("language", "Language (word finding, paraphasia)");
        $this->addTextAreaElement("hand_writing", "Hand writing");
        $this->addTextAreaElement("concentration_attention", "Concentration/attention (e.g. capacity to do multiple tasks)");
        $this->addTextAreaElement("orientation", "Orientation in time and space");
        $this->addTextAreaElement("planning_organizing", "Planning/organizing");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>Everyday life habit: autonomy</b>");
        $this->addTextAreaElement("hygiene", "Hygiene");
        $this->addTextAreaElement("dressing", "Dressing");
        $this->addTextAreaElement("cleaning", "Cleaning");
        $this->addTextAreaElement("washing", "Washing");
        $this->addTextAreaElement("cooking", "Cooking");
        $this->addTextAreaElement("shopping_grocery", "Shopping/grocery");
        $this->addTextAreaElement("banking", "Banking");
        $this->addTextAreaElement("medication_management", "Medication management");
        $this->addTextAreaElement("appointments_management", "Appointments management");
        $this->addTextAreaElement("driving", "Driving");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>Sensorium:</b>");
        $this->addTextAreaElement("vision", "Vision");
        $this->addTextAreaElement("hearing", "Hearing");
        $this->addTextAreaElement("tasting_smelling", "Tasting/smelling");
        $this->addTextAreaElement("touch", "Touch");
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


}
?>

<?php

require_once('RequiredIf.inc');


class NDB_BVL_Instrument_AD8 extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

    var $yesNo = array(null=>"", "yes"=>"Yes, a change", "no"=>"No, no change", "dont_know"=>"Don't know", "not_answered"=>"Not Answered");
    
    var $scoreLabels = array(
           "total_score",
           );

    /*
       INSERT INTO test_names VALUES ('', 'inclusion_exclusion', 'Demographics', '0', '1');

       INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'AD8_page1', 'Exclusionary Factors', 1);
       INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'AD8_page2', 'Medical History or MRI/Sedation', 2);

       INSERT INTO test_battery VALUES ('', 'inclusion_exclusion', '150', '210', 'Y', 'Screening', '1');
       INSERT INTO test_battery VALUES ('', 'inclusion_exclusion', '300', '420', 'Y', 'Screening', '2');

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
        $this->testName = "AD8";           // test_names.Test_name
        $this->table = 'AD8';              // name of database table corresponding to instrument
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
        $this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate'); 

        $this->localDefaults = array_merge($this->localDefaults, array());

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
        if(ereg("AD8(_page[0-9]+)",$this->page,$matches)){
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
        $this->form->addElement('header', 'instrument_title', "AD8 Dementia Screening Interview");
        $this->form->addElement("static", null, "</br>");


        // automatically adds examiner & date of administration
        $this->_addMetadataFields();
        $this->form->addElement("static", null, "</br>");

        $config =& NDB_Config::singleton();
        $this->dateOptions = array(
                'language' => 'en',
                'format'   => 'YMd',
                'minYear'  => $config->getSetting('startYear'),
                'maxYear'  => $config->getSetting('endYear'),
                'addEmptyOption' => true,
                'emptyOptionValue' => null
                );

    }

    function _page1(){

        $this->form->addElement("header", null, "AD8 Dementia Screening Interview");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "test_done", "Was this test done at this visit?", array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered"));
        $this->addTextAreaElement("test_done_no_reason", $this->indent . "If no, specify reason:", array("test_done{@}=={@}no"), "Required if test not done");
        $this->form->addElement("select", "1_judgment_problems", "1. Does your family member have problems with judgment (problems making decisions, bad financial decisions, problems with thinking, etc.)?", $this->yesNo);
        $this->XINRegisterRule("1_judgment_problems", array("test_done{@}!={@}no"), "Required if test was done");
        $this->form->addElement("select", "2_less_interest", "2. Does your family member show less interest in hobbies/activities?", $this->yesNo);
        $this->XINRegisterRule("2_less_interest", array("test_done{@}!={@}no"), "Required if test was done");
        $this->form->addElement("select", "3_repeat", "3. Does your family member repeat the same things over and over (questions, stories, or statements)?", $this->yesNo);
        $this->XINRegisterRule("3_repeat", array("test_done{@}!={@}no"), "Required if test was done");
        $this->form->addElement("select", "4_trouble_learning_tool", "4. Does your family member have trouble learning how to use a tool, appliance, or gadget (e.g., VCR, computer, microwave, remote control)?", $this->yesNo);
        $this->XINRegisterRule("4_trouble_learning_tool", array("test_done{@}!={@}no"), "Required if test was done");
        $this->form->addElement("select", "5_forget_month_year", "5. Does your family member forget the correct month or year?", $this->yesNo);
        $this->XINRegisterRule("5_forget_month_year", array("test_done{@}!={@}no"), "Required if test was done");
        $this->form->addElement("select", "6_trouble_financial_affairs", "6. Does your family member have trouble handling complicated financial affairs (balancing checkbook, income taxes, paying bills, etc.)?", $this->yesNo);
        $this->XINRegisterRule("6_trouble_financial_affairs", array("test_done{@}!={@}no"), "Required if test was done");
        $this->form->addElement('select', "7_trouble_appointments", "7. Does your family member have trouble remembering appointments?", $this->yesNo);
        $this->XINRegisterRule("7_trouble_appointments", array("test_done{@}!={@}no"), "Required if test was done");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "8_daily_memory_trouble", "8. Does your family member have daily problems with thinking or memory?", $this->yesNo);
        $this->XINRegisterRule("8_daily_memory_trouble", array("test_done{@}!={@}no"), "Required if test was done");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", "total_score", "<b>Total Score</b>");
        $this->form->addElement("static", null, "</br>");

    }

    function score() {

        //null scores
        $this->_nullScores($this->scoreLabels);

        //get the saved scores
        $db =& Database::singleton();
        if(Utility::isErrorX($db)) {
            return PEAR::raiseError ("Could not connect to database".$db->getMessage());
        }

        $answers = $db->pselect("SELECT 1_judgment_problems, 2_less_interest, 3_repeat, 4_trouble_learning_tool, 5_forget_month_year, 6_trouble_financial_affairs, 7_trouble_appointments, 8_daily_memory_trouble from AD8 where CommentID=:cid", array("cid"=>$this->commentID));
        if(Utility::isErrorX($answers)) {
            return PEAR::raiseError ("Could not connect to database".$answers->getMessage());
        }

        $scores['total_score'] = 0; 
        foreach ($answers as $ans_array) {
            foreach ($ans_array as $field=>$answer) {
                if ($answer == 'yes') {
                    $scores['total_score'] += 1; 
                } elseif ($answer != 'yes' && $answer != 'no') {
                    $dontScore = true;
                    break;
                }
            }
            if ($dontScore) {
                $scores['total_score'] = null;
                break;
            }
        }

        $resultScores = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));
        if($db->isError($resultScores)) {
            return PEAR::raiseError("Could not save total score: ". $resultScores->getMessage());
        }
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

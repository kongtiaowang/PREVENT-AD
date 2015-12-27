<?php
/**
 * This file contains any static helper functions used by Loris that don't
 * fit elsewhere or are used in many different modules.
 *
 * PHP Version 5
 *
 * @category Main
 * @package  Loris
 * @author   Loris Team <loris.mni@bic.mni.mcgill.ca>
 * @license  http://www.gnu.org/licenses/gpl-3.0.txt GPLv3
 * @link     https://www.github.com/aces/Loris/
 */
require_once 'PEAR.php';
require_once "NDB_Config.class.inc";
require_once 'NDB_Factory.class.inc';
/**
 * A class for holding a set of (static) utility/helper functions in a
 * single namespace.
 *
 * @category Main
 * @package  Loris
 * @author   Loris Team <loris.mni@bic.mni.mcgill.ca>
 * @license  http://www.gnu.org/licenses/gpl-3.0.txt GPLv3
 * @link     https://www.github.com/aces/Loris/
 */
class Utility extends PEAR
{
    /**
     * This is identical to PEAR::isError from PEAR only the function
     * has the static keyword. This is required because PEAR::isError
     * being called staticly throws a warning in newer versions of PHP
     * It should be used everywhere in the code instead of PEAR::isError
     *
     * @param object         $data The data to check if it is an error
     * @param string|integer $code If a string, check that data also has
     *                             the message of $code before returning true.
     *                             If an integer, the error must also have
     *                             the same error code for isErrorX to be
     *                             true
     *
     * @return boolean true if data is a PEAR error object
     */
    static function isErrorX($data, $code=null)
    {
        if (!is_a($data, 'PEAR_Error')) {
            return false;
        }
        if (is_null($code)) {
            return true;
        } elseif (is_string($code)) {
            return $data->getMessage() == $code;
        }
        return $data->getCode() == $code;
    }

    /**
     * Builds a query string
     *
     * @param  array   Array of parameters to put into query string
     * @return string
     * @access public
     */
    function unparse_str ($params) {
        $str = '';
        foreach ($params as $key => $value) {
            if(is_array($value)) {
                foreach($value AS $vkey => $vval) {
                    $str .= (strlen($str) < 1) ? '' : '&';
                    $str .= $key . rawurlencode("[$vkey]") . '=' . rawurlencode($vval);
                }
            } else {
                $str .= (strlen($str) < 1) ? '' : '&';
                $str .= $key . '=' . rawurlencode($value);
            }
        }
        return ($str);
    }

    function getColumnThresholdCount(){
        $config =& NDB_Config::singleton();
        // get the list of Subprojects
        $column_threshold= $config->getSetting('columnThreshold');
        return $column_threshold;
    }


    /**
     * Converts a multi-dimensional array to a one-dimensional array
     *
     * @param  array   The multi-dimensional array
     * @return string
     * @access public
     */
    function reduce($array)
    {
        $string = array_reduce($array, array('Utility', 'crunch'));
        return (!empty($string)) ? explode('`', $string) : array();
    }


    /**
     * Implodes a multi-dimensional array using array_reduce()
     *
     * @note           If any element of the array contains a backtick, you'll run into trouble
     * @param  mixed
     * @param  mixed
     * @return string
     * @access public
     */
    function crunch($x, $y)
    {
        $a = (is_array($x)) ? array_reduce($x, array('Utility', 'crunch')) : $x;
        $b = (is_array($y)) ? array_reduce($y, array('Utility', 'crunch')) : $y;
        return (!empty($a)) ? "$a`$b" : $b;
    }

    function _daysInPrevMonth($month, $year) {
        if($month == 1) {
            return Utility::_daysInMonth(12, $year-1);
        }
        return Utility::_daysInMonth($month-1, $year);
    }

    function _daysInMonth($month, $year, $calcLeapYear = true) {
        /* Thirty days has September (9), April (4), June (6), and November (11)
           all the rest have 31 except February, etc etc */
        $thirty_days = array(4, 6, 9, 11);
        if($month == 2) {
            if($calcLeapYear == false) {
                return 28;
            }
            if(Utility::_IsLeapYear($year)) {
                return 29;
            }
            return 28;
        }
        if(!in_array($month, $thirty_days)) {
            return 31;
        }
        return 30;
    }

    function _IsLeapYear($year) {
        if($year % 400 == 0)
            return true;
        if($year % 100 == 0)
            return false;
        if($year % 4 == 0 )
            return true;
        return false;
    }

    function _ExtraLeapDays($testdate, $dob) {
        $extra = 0;
        foreach(range($dob['year'], $testdate['year']) as $year) {
            if(Utility::_IsLeapYear($year) ) {
                if($year == $testdate['year']) {
                    if(($testdate['mon'] > 2) || 
                            ($testdate['mon'] == 2 && $testdate['day'] == 29))
                    {
                        $extra++;
                    }
                } elseif($year == $dob['year']) {
                    if($dob['mon'] <= 2)
                    {
                        $extra++;
                    }
                } else {
                    $extra++;
                }
            }
        }
        return $extra;
    }
    /**
     * computes an age in years:months:days (assumes 30 days per months)
     *
     * @param  string  date of birth (or first date), formatted YYYY-MM-DD
     * @param  string  date of testing (or second date), formatted YYYY-MM-DD
     * @return mixed   an array with keys 'year', 'mon', 'day' containing the computed age, or a PEAR::Error object
     * @access public
     * @static
     */
    function calculateAge($dob, $testdate)
    {
        if(!preg_match("/([0-9]{4})-?([0-9]{1,2})-?([0-9]{1,2})/", $dob, $matches)) {
            return PEAR::raiseError("Argument 1 does not match expected date format (YYYY-MM-DD)");
        }
        $dob = array('year'=>$matches[1], 'mon'=>$matches[2], 'day'=>$matches[3]);

        if(!preg_match("/([0-9]{4})-?([0-9]{1,2})-?([0-9]{1,2})/", $testdate, $matches)) {
            return PEAR::raiseError("Argument 2 does not match expected date format (YYYY-MM-DD)");
        }
        $testdate = array('year'=>$matches[1], 'mon'=>$matches[2], 'day'=>$matches[3]);

        //$testdate['day'] += Utility::_extraLeapDays($testdate, $dob);
        if($testdate['day'] < $dob['day']) { 
            $testdate['day']+= Utility::_daysInPrevMonth($testdate['mon'], $testdate['year']); 
            $testdate['mon']--; 
        }
        if($testdate['mon'] < $dob['mon']) { 
            $testdate['mon']+= 12; 
            $testdate['year']--; 
        }

        $age = array('year'=>$testdate['year'] - $dob['year'],
                'mon' =>$testdate['mon'] - $dob['mon'],
                'day' =>$testdate['day'] - $dob['day']);

        return $age;
    }

    /**
     * Returns a list of available ethnicities that can be assigned to subjects
     *
     * @return array       an associative array("ethnicity" => "ethnicity")
     * @throws PEAR_Error
     * @access public
     * @static
     */
    function getEthnicityList()
    {
        $DB =& Database::singleton();

        // get the list of ethnicities
        $query = "SELECT DISTINCT Race as Ethnicity FROM ethnic WHERE Race <> ''";

        // execute the query
        $DB->select($query, $result);
        if (PEAR::isError($result)) {
            return PEAR::raiseError("DB Error: ".$result->getMessage());
        }

        // fix the array
        $list = array();
        foreach ($result as $row) {
            $list[$row["Ethnicity"]] = $row["Ethnicity"];
        }
        return $list;
    }

    /**
     * Returns a list of existing ethnicities of all candidates
     *
     * @return array       an associative array("ethnicity" => "ethnicity")
     * @throws PEAR_Error
     * @access public
     * @static
     */
    function getListOfSubjectEthnicities()
    {
        $DB =& Database::singleton();

        // get the list of ethnicities
        $query = "SELECT DISTINCT Ethnicity FROM candidate WHERE Ethnicity NOT IN (NULL, '') ORDER BY Ethnicity";
        // execute the query

        $DB->select($query, $result);
        if (PEAR::isError($result)) {
            return PEAR::raiseError("DB Error: ".$result->getMessage());
        }

        // fix the array
        $list = array();
        foreach ($result as $row) {
            $list[$row["Ethnicity"]] = $row["Ethnicity"];
        }
        return $list;
    }

    /**
     * Returns a list of study sites
     *
     * Study site if a site that actively collects study data
     *
     * @params bool        return only study sites, or not
     * @throws PEAR_Error
     * @return array       an associative array("center ID" => "site name")
     * @access public
     * @static
     */
    function getSiteList($study_site = true, $DCC = true)
    {
        $DB =& Database::singleton();

        // get the list of study sites - to be replaced by the Site object
        $query = "SELECT CenterID, Name FROM psc ";
        if ($study_site) {
            if (!$DCC)
                $query .= "WHERE Study_site='Y' AND Name != 'DCC'";
        }
        else {
            if (!DCC)
                $query .= "WHERE Name != 'DCC'";

        }

        $DB->select($query, $result);
        if(PEAR::isError($result)) {
            return PEAR::raiseError("DB Error: ".$result->getMessage());
        }

        // fix the array
        $list = array();
        foreach ($result as $row) {
            $list[$row["CenterID"]] = $row["Name"];
        }
        return $list;
    }

        /**
     * Returns a list of study Visit Labels
     * @throws PEAR_Error
     * @return array  an array("" => "visit_label")
     * @access public
     * @static
     */
    function getExistingVisitLabels($projectID = null)
    {
        $factory = NDB_Factory::singleton();
        $db = $factory->database();
        if($projectID != null) {
            $ExtraProject_Criteria = ' AND (c.ProjectID IS NULL OR c.ProjectID=' . $projectID . ')';
        } else {
            $ExtraProject_Criteria ='';
        }
        $query = "SELECT DISTINCT Visit_label FROM session s 
        JOIN candidate c ON (s.CandID = c.Candid) 
        JOIN psc ON (s.CenterID = psc.CenterID)
        WHERE c.Active = 'Y' AND s.Active = 'Y' AND c.PSCID NOT LIKE '%scanner%' AND psc.CenterID!= '1'
        $ExtraProject_Criteria ORDER BY Visit_label";
        $visitlabels = $db->pselect($query,array());
        $visits = array();
        for ($i =0 ;$i<count($visitlabels) ; $i++){
            $visits[$visitlabels[$i]['Visit_label']] = ($visitlabels[$i]['Visit_label']);
        }
        return $visits;
     }
    

    function getVisitList()
    {
        $DB =& Database::singleton();

        $query = "SELECT Visit_label from Visit_Windows";

        $DB->select($query, $result);
        if(PEAR::isError($result)) {
            return PEAR::raiseError("DB Error: ".$result->getMessage());
        }

        $list = array();
        foreach ($result as $row) {
            $list[$row["Visit_label"]] = $row["Visit_label"];
        }
        return $list;
    }

    /**
     * Returns the test name associated with a given commentID
     * @throws PEAR_Error
     * @return string
     * @access public
     * @static
     */
    function getTestNameByCommentID($commentID)
    {
        $db =& Database::singleton();

        $query = "SELECT Test_name FROM flag WHERE CommentID='$commentID'";
        $testName = $db->selectOne($query);

        if(PEAR::isError($testName)) {
            return PEAR::raiseError("Could not get test name: ".$testName->getMessage());
        }

        return $testName;
    }

    /**
     * Cleans a string to make it safe for variables and such
     * @param  string  the string to clean
     * @return string  the cleaned string
     * @access public
     * @static
     */
    function getCleanString($string)
    {
        $string = trim($string);
        $string = str_replace('  ', ' ', $string);
        $string = str_replace(' ', '_', $string);
        $string = str_replace("'", '', $string);
        $string = str_replace('"', '', $string);
        $string = ereg_replace('[^A-Za-z0-9_/-]*', '', $string);
        $string = strtolower($string);
        return $string;
    }

    /**
     * Transforms a config structure (such as in PSCID) into a
     * Perl-compatible regex expression for validation
     *
     * @return string              the regex pattern
     * @param  array  $structure   the structure root
     * @param  string $siteAbbrev  the site abbreviation, sometimes used as part of the PSCID
     * @static
     * @access public
     */
    function structureToPCRE($structure, $siteAbbrev=null)
    {
        $seqs = $structure['seq'];
        // handle the situation where there exists only one seq
        if(isset($seqs['#'])) $seqs = array($seqs);
        $regex = "";
        foreach($seqs AS $seq) {
            $unit = "";

            switch($seq['@']['type']) {
                case 'alpha':
                    $unit .= '[a-z]';
                    break;

                case 'alphanumeric':
                    $unit .= '[0-9a-z]';
                    break;

                case 'numeric':
                    $unit .= '[0-9]';
                    break;

                case 'static':
                    $unit .= '('.$seq['#'].')';
                    break;

                case 'set':
                    if(strpos($seq['#'], '|') !== false) {
                        $unit .= '('.$seq['#'].')';
                    } else {
                        $unit .= '['.$seq['#'].']';
                    }
                    break;

                case 'siteAbbrev':
                    $unit .= $siteAbbrev;
                    break;
            } // end switch

            $length = "";
            if(isset($seq['@']['length'])) {
                $length .= $seq['@']['length'];
            } elseif(isset($seq['@']['minLength'])) {
                $length .= $seq['@']['minLength'];
            } else {
                $length .= '1';
            }

            $length .= ',';

            if(isset($seq['@']['length'])) {
                $length .= $seq['@']['length'];
            } elseif(isset($seq['@']['maxLength'])) {
                $length .= $seq['@']['maxLength'];
            } elseif(!isset($seq['@']['length']) && !isset($seq['@']['minLength'])) {
                $length .= '1';
            }

            $regex .= $unit.'{'.$length.'}';

        } // end foreach seq

        return '/^'.$regex.'$/i';
    }

    /**
     * merges two arrays recursively, overwriting values of the first
     * with the second.  the one "strange" bit is that if there exists
     * a set of 2 or more sibling elements with the same name, then
     * the entire set will be replaced rather than recursively merged.
     *
     * @param  array  $structure   the structure root
     * @param  string $siteAbbrev  the site abbreviation, sometimes used as part of the PSCID
     * @return string              the regex pattern
     * @static
     * @access public
     */
    function array_merge_recursive_overwriting($array1, $array2, $merged_array=null)
    {
        if (empty($merged_array)) $merged_array = $array1;
        foreach ($array2 AS $key=>$value) {
            if (is_array($array1[$key]) && isset($array1[$key][0])) {
                $merged_array[$key] = $value; 
            } elseif (is_array($array2[$key]) && !isset($array2[$key][0])) {
                Utility::array_merge_recursive_overwriting($array1[$key], $array2[$key], &$merged_array[$key]);
            } else {
                $merged_array[$key] = $value;
            }
        }
        return $merged_array;
    }

    /**
     * returns a list of bvl instruments
     * returns a list of instruments for a timepoint's stage ($stage). If no stage arg is passed, return the full list for all stages
     * @param int age in days
     * @param string study stage (screening or visit)
     * @return array list of instruments
     * @throws PEAR::error
     * @static
     * @access public
     */
    function lookupBattery($age, $stage=null)
    {
        $DB =& Database::singleton();

        // craft the select query
        $query = "SELECT t.Test_name FROM test_battery b JOIN test_names t ON (t.Test_name=b.Test_name) WHERE b.AgeMinDays<='$age' AND b.AgeMaxDays>='$age' AND b.Active='Y'";

        if(!is_null($stage)) {
            $query .= " AND b.Stage='$stage'";
        }

        $query .= " GROUP BY Test_name ORDER BY Test_name";

        // get the list of instruments
        $rows = array();
        $tests = array();
        $DB->select($query, $rows);
        if(PEAR::isError($rows)) {
            fwrite(STDERR, "Could not lookup battery from database: ".$rows->getMessage());
            return false;
        }

        // repackage the array
        foreach($rows AS $row) {
            $tests[] = $row['Test_name'];
        }

        // return an array of test names
        return $tests;
    }

    //toArray ensures that $var is a collection of $var elements, not just a single element
    //If this makes no sense to you, examine the way the xml parser deals with multiple elements of the same name.
    //Note: This does not change a string into an array with one string element
    function toArray($var){
        if(!isset($var[0])) {
            $var = array($var);
        }
        return $var;
    }

    //asArray ensures that $var is a collection elements, not just a single element
    //Not the same as toArray, apparently.
    function asArray($var){
        if(!is_array($var)) {
            return array($var);
        }
        return $var;
    }

    //Explodes an encapsulted, delimited string like 'hello','my name is \'bob\'', 'etc'
    function explodeEncapsulated($seperator, $delimiter, $string){
        $state=0;
        $output=$string;
        $output_index=0;

        for($i=0;$i<strlen($string);$i++){
            switch($string[$i]){
                case $delimiter:
                    if($string[$i-1]!="\\"){
                        $output=substr_replace($output,"",$output_index, 1);
                        $output_index--;
                    }
                    break;

                case $seperator:
                    if($state%2==0){
                        $output=substr_replace($output,"{@}",$output_index, 1);
                        $output_index+=2;
                    }
                    break;
            }
            $output_index++;
        }
        $output=str_replace("\\".$delimiter, $delimiter, $output);
        return explode("{@}",$output);
    }


    //From php.net    
    function arrayMergeKeepKeys() {
        $arg_list = func_get_args();
        foreach((array)$arg_list as $arg){
            foreach((array)$arg as $K => $V){
                $Zoo[$K]=$V;
            }
        }
        return $Zoo;
    }

    // from php.net comments
    function in_array_insensitive($item, $array) {
        $item = &strtoupper($item);
        foreach($array as $element) {
            if ($item == strtoupper($element)) {
                return true;
            }
        }
        return false;
    }

    function Flatten($Arr) {
        return $Arr['Test_name'];
    }

    function FlattenFull($Arr) {
        return $Arr['Full_name'];
    }

    function getAllInstruments() {
        $DB =& Database::singleton();
        $instruments_q = $DB->pselect("SELECT Test_name,Full_name FROM test_names", array());
        foreach($instruments_q as $key){
            $instruments[$key['Test_name']]=$key['Full_name'];
        }

        return $instruments;
    }

    function getAllInstrumentsExcept($exception) {
        $DB =& Database::singleton();
        $instruments_q = $DB->pselect("SELECT Test_name,Full_name FROM test_names where Test_name!=:exception", array('exception'=>$exception));
        foreach($instruments_q as $key){
            $instruments[$key['Test_name']]=$key['Full_name'];
        }

        return $instruments;
    }

    function getScoredInstruments() {
        $All = Utility::getAllInstruments();
        $Scored = array();
        $Nothing = array();
        foreach($All as $test_name => $full_name) {
            if(Utility::getScoreColsForInstrument($test_name) != $Nothing) {
                $Scored[] = $test_name;
            }
        }
        return $Scored;
    }

    function getScoreColsForInstrument($inst) {
        require_once "NDB_BVL_Instrument.class.inc";
        $i = NDB_BVL_Instrument::factory($inst, '', '', true);
        if(isset($i->scoreLabels)) {
            $score = $i->scoreLabels;
        } elseif(isset($i->scoreCols)) {
            $score = $i->scoreCols;
        } elseif(isset($i->scores)) {
            $score = $i->scores;
        }
        if(isset($score[0])) {
            return $score;
        } else {
            if($score != null) {
                return array_keys($score);
            }
        }
        return array();
    }
    /*
       function Flatten($Arr) {
       return $Arr['Test_name'];
       }
     */
    /* This needs to be in Utilities, since it depends on both FYI and 
     * ADI-R, both need to use it. 
     */
    function FlattenID($arr) {
        return $arr['ID'];
    }
    function GetSupplementalGrantStatus($sessionID) {
        $timePoint =& TimePoint::singleton($sessionID);

        if(PEAR::isError($timePoint)) {
            return PEAR::raiseError("Timepoint Error ".$timePoint->getMessage());
        }

        $tpd = $timePoint->getData();
        if($tpd['Visit_label'] == 'v06' || $tpd['Visit_label'] == 'V06') {
            return 'Parent Grant';
        }
        $CommentStart = $tpd['CandID'] . $tpd['PSC'] . '%';
        $DB =& Database::singleton();
        $fyi_risk_score = $DB->pselectOne("SELECT risk_score FROM fyi WHERE CommentID LIKE :CommentStart", 
                array('CommentStart' => $CommentStart));
        if(is_null($fyi_risk_score)) {
            return 'N/A';
        } else if ($fyi_risk_score < 10) {
            return 'Supplemental Grant';
        } else {
            if($tpd['Visit_label'] == 'v12' || $tpd['Visit_label'] == 'V12') {
                return 'Parent Grant';
            } else if($tpd['Visit_label'] == 'v24' || $tpd['Visit_label'] == 'V24') {
                $adi_r_diagnosis = $DB->pselectOne('SELECT summary_diagnosis FROM adi_r_subject WHERE CommentID LIKE :CommentStart', 
                        array('CommentStart' => $CommentStart));
                if($adi_r_diagnosis == 'ASD+') {
                    return 'Parent Grant';
                } else if ($adi_r_diagnosis == 'ASD-') {
                    return 'Supplemental Grant';
                } else {
                    return 'N/A';
                }
            }
        }
        return '';
    }
    /* Set the session_status for the Grant Status field for anything that
     * Depends on this SessionID. Note that multiple sessions of the same
     * candidate may be affected by this session, so we just get all
     * sessions for the candidate, and reset them all.
     */

    function SetSupplementalGrantStatus($SessionID) {
        $DB =& Database::singleton();
        $IDs = $DB->pselect("SELECT ID FROM session WHERE CandID=(SELECT CandID FROM session WHERE ID=:SessionID)", array(":SessionID"=>$SessionID));
        print_r($IDs);
        $IDs_string = join(',', array_map(array('Utility', 'FlattenID'),$IDs));
        $DB->run("delete from session_status WHERE ID IN ($IDs_string) AND Name='Grant Status'");
        foreach($IDs as $ID ) {
            $DB->insert("session_status", array(
                        'SessionID' => $ID['ID'],
                        'Name' => "Grant Status", 
                        'Value' => Utility::GetSupplementalGrantStatus($ID['ID'])));
        }
        //$DB->run("delete from session_status WHERE SessionID IN ($IDs_string) AND Name='Grant Status'");
    }
    
    /**
     * Get the list of sites as an associative array
     *
     * @param boolean $study_site if true only return study sites from psc
     *                            table
     * @param boolean $DCC        Whether the DCC should be included or not
     *
     * @return Associative array of the form CenterID => Site Name.
     *         Note that even though CenterID is numeric, the array
     *         should be interpreted as an associative array since the keys
     *         refer to the centerID, not the array index.
     */
    function getAssociativeSiteList($study_site = true, $DCC = true)
    {
        $DB =& Database::singleton();
        // get the list of study sites - to be replaced by the Site object
        $query = "SELECT CenterID, Name FROM psc ";
        if ($study_site) {
            $query .= "WHERE Study_site='Y'";
        }
        if (!$DCC) {
            $query .= " AND Name != 'DCC'";
        }
        $result = $DB->pselect($query, array());
        // fix the array
        $list = array();
        foreach ($result as $row) {
            $list[$row["CenterID"]] = $row["Name"];
        }
        return $list;
    }

    /**
     * Returns a list of study Projects
     *
     * @return array an associative array("projectID" => "project title")
     * @access public
     */
    static function getProjectList()
    {
        $factory = NDB_Factory::singleton();
        $DB      = $factory->database();
        // get the list of projects
        $projects = $DB->pselect("SELECT * FROM Project", array());
        $project  = array();
        foreach ($projects as $row) {
            $project[$row['ProjectID']] = $row['Name'];
        }
        return $project;
    }
    
    /**
     * Returns a list of study Subprojects
     *
     * @param integer $projectID The project for which you would like
     *                           to get the subprojects
     *
     * @return array       an associative array("SubprojectID" => "Subproject title")
     */
    static function getSubprojectList($projectID = null)
    {
        $factory = NDB_Factory::singleton();
        $DB      = $factory->database();
        $config  = $factory->config();
        if (!is_null($projectID)) {
            $subprojects = $DB->pselect(
                "SELECT * FROM subproject " .
                "JOIN project_rel USING (SubprojectID) WHERE ProjectID=:pID",
                array('pID' => $projectID)
            );
        } else {
            $subprojects = $DB->pselect("SELECT * FROM subproject", array());
        }
        $subprojs = array();
        foreach ($subprojects as $row) {
            $subprojs[$row['SubprojectID']] = $row['title'];
        }
        return $subprojs;
    }
    /**
     * Returns a list of study Subprojects associated with a project
     *
     * @param integer $projectID The project for which you would like
     *                           to get the subprojects
     *
     * @return array an associative array("SubprojectID" => "Subproject title")
     */
    static function getSubprojectsForProject($projectID = null)
    {
        return self::getSubprojectList($projectID);
    }
    
    static function NumericArray($arr) {
    	if(!is_array($arr)) {
    		return false;
    	}
    	$keys = array_keys($arr);
    	if(count($keys) === 0) {
    		return false;
    	}
    	return isset($arr[0]);
    }

    /**
     * This function takes two strings. If one string has a
     * suffix which is a prefix of the other, it will return
     * the part of the second string minus the common
     * suffix/prefix.
     *
     * This is mostly used for removing pieces of a relative
     * URL in a way that can be concatinated to an absolute
     * URL without duplicating components. ie.
     *
     * removeCommonAffix("http://localhost/foo", "/foo/bar")
     *
     * would return "/bar", which can then be concatenated
     * to "http://localhost/foo" to form the URL
     * "http://loclahost/foo/bar"
     *
     * @param string $suffixStr The string which may contain a common affix
     *                          at the end of the string
     * @param string $prefixStr The string to compare the suffix string to
     *
     * @return string $prefixStr minus the largest common piece of $suffixStr
     */
    function removeCommonAffix($suffixStr, $prefixStr)
    {
        $lastFound = '';
        // Start from the end of $suffixStr and work backwords, to make sure
        // it fails fast in the event that there's nothing in common.
        for ($i = strlen($suffixStr)-1; $i >= 0; $i -= 1) {
            $piece = substr($suffixStr, $i);
            $found = strpos($prefixStr, $piece);
            if ($found === 0) {
                // The current substring starts at index 0 in prefixStr, so we
                // know that it's a prefix. Keep track of it.
                $lastFound = $piece;
            } else if ($found === false) {
                // The current substring doesn't appear anywhere in
                // $prefixStr, so return the last known complete prefix.
                // There's no chance that a larger string is going to
                // be a prefix either.
                return substr($prefixStr, strlen($lastFound));
            } else {
                // Otherwise, the string appears somewhere, but isn't at the
                // beginning of the string. Keep going because this might be
                // the middle of a larger prefix.
            }
        }
        return $prefixStr;
    }

    /**
    * Coverts array into CSV string
    *
    * @param array $array the array to be converted
    *
    * @return string CSV string of data
    */
    static function arrayToCSV($array)
    {
        $fp = fopen("php://temp", 'w+');
        fputcsv($fp, $array['headers']);
        foreach ($array['data'] as $item) {
            fputcsv($fp, $item);
        }
        // Read what we have written.
        rewind($fp);
        $csv_string = stream_get_contents($fp);
        fclose($fp);
        return $csv_string;
    }

    /**
     * Get all the sourcefrom instruments from parameter_type (which
     * exist in the data_integrity flag table)
     *
     * @return  Associative array of the form array('Full Name' => 'Full Name')
     * @note    This should be moved out of the Utility class into whatever
     *       module uses it. (Data team helper?)
     * @note    Function comment written by Dave, not the author of this function.
     * @cleanup
     */
    static function getSourcefrom()
    {
        $DB =& Database::singleton();
        $sourcefrom = $DB->pselect(
            "SELECT DISTINCT t.Full_name FROM parameter_type pt
            JOIN data_integrity_flag di ON (pt.Name = di.Name)
            JOIN test_names t ON (t.test_name = pt.sourcefrom)
            WHERE pt.sourcefrom IS NOT NULL
            ORDER BY t.Full_name",
            array()
        );
        foreach ($sourcefrom as $table) {
            if (!is_null($table)) {
                $result[$table['Full_name']] = $table['Full_name'];
            }
        }
        return $result;
    }
    /**
     * Returns all the sourcefrom instruments from parameter_type
     *
     * @param string $instrument If specified, return fields from this
     *                           test_name
     * @param string $commentID  If specified, return fields for this
     *                           commentid
     * @param string $name       If specified, return fields for this
     *                           parameter_type name
     *
     * @return  Array of the form array(
     *              0 => array(
     *                   'SourceField' => value
     *                   'Name'        => name
     *
     *              )
     *         )
     * @note    This should be moved out of the Utility class into whatever
     *       module uses it. (Data team helper?)
     * @note    Function comment written by Dave, not the author of this function.
     * @cleanup
     */
    static function getSourcefields($instrument=null,$commentID=null,$name=null)
    {
        $DB =& Database::singleton();
        //get sourcefield using instrument
        if (!is_null($instrument)) {
            $sourcefields = $DB->pselect(
                "SELECT SourceField, Name FROM parameter_type
                WHERE queryable='1' AND sourcefrom = :sf
                ORDER BY Name",
                array('sf' => $instrument)
            );
        } elseif (!is_null($commentID)) { //get sourcefield using commentid
            $instrument   = $DB->pselectOne(
                "SELECT Test_name FROM flag WHERE CommentID = :cid",
                array('cid' => $commentID)
            );
            $sourcefields = $DB->pselect(
                "SELECT SourceField, Name FROM parameter_type 
                WHERE queryable = '1' AND sourcefrom = :instrument
                ORDER BY Name",
                array('instrument' => $instrument)
            );
        } elseif (!is_null($name)) { //get all source fields
            $sourcefields = $DB->pselectRow(
                "SELECT * FROM parameter_type WHERE Name = :pn",
                array('pn' => $name)
            );
        }
        return $sourcefields;
    }

    /**
     * Replace the empty string with null in specified field
     * in an array passed in as an argument. This undoes the
     * damage that Smarty causes by making nulls in a dropdown
     * the empty string.
     *
     * This is needed before calling $db->insert() on any integer
     * fields, because mysql considers '' to be 0, not null if
     * the database column is of type integer. Failing to call this
     * function will result in '' being saved as 0 for fields where
     * the backend data type is int.
     *
     * @param array  $arr   A reference to an array being saved to
     *                      the database. This array may be modified
     *                      by calls to this function.
     * @param string $field The field for which '' should be converted
     *                      to null.
     *
     * @return array The same array passed in, after modifications.
     */
    public static function nullifyEmpty(&$arr, $field)
    {
        if ($arr[$field] === '') {
            $arr[$field] = null;
        }
        return $arr;
    }
    
}
?>

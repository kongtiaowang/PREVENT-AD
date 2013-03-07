<?php
require_once 'NDB_Menu.class.inc';
//require_once 'NDB_Menu_Filter_reliability.class.inc';

/**
 * The welcome menu
 * @package main
 */
class NDB_Menu_statistics extends NDB_Menu
{
    function _inCenter($centerID, $Centres) {
        foreach ($Centres as $Centre) {
            if($Centre['NumericID'] == $centerID) {
                return TRUE;
            }
        }
        return FALSE;
    }

    function array_find($needle, $haystack) {
        if(!is_array($haystack)) return false;
        foreach ($haystack as $key=>$item) {
            $item = '/' . $item . '/i';
            if (preg_match($item, $needle)) {
                return $key;
            }
        }
        return false;
    }

    function render_stats_table($header, $subcats, $visits, $dropdown_name, $dropdown_opt, $dropdown_selected, $centres, $data, $Subsection="") {
        $tpl_data = array();
        $tpl_data['test_name'] = $_REQUEST['test_name'];
        $tpl_data['Subsection'] = $Subsection;
        $tpl_data['Visits'] = $visits;
        $smarty = new Smarty_neurodb();
        $tpl_data['Header'] = $header;
        $tpl_data['Subcategories'] = $subcats;
        $tpl_data['Subprojects'] = Utility::getSubprojectList(); 
        $tpl_data['DropdownName'] = $dropdown_name;
        $tpl_data['DropdownOptions'] = $dropdown_opt;
        $tpl_data['DropdownSelected'] = $dropdown_selected;
        $tpl_data['Centers'] = $centres;
        foreach($data as $row) {
            $subproj = $row['SubprojectID'];
            $vl = $row['VLabel'];
            $subcat = $row['Subcat'];
            $center = $row['CenterID'];

            $matches = $this->array_find($vl, $visits);

            //            if(array_search($vl, $visits) !== FALSE && array_search($subcat, $subcats) !== FALSE && $this->_inCenter($center, $centres) !== FALSE) {
            if($matches !==FALSE && array_search($subcat, $subcats) !== FALSE && $this->_inCenter($center, $centres) !== FALSE) {
                $tpl_data['data'][$subproj][$vl][$subcat] += $row['val'];
                $tpl_data['data'][$subproj][$vl]['total'] += $row['val'];
                $tpl_data['data'][$subproj][$subcat] += $row['val'];
                $tpl_data['data'][$vl][$subcat] += $row['val'];
                $tpl_data['data'][$vl]['total'] += $row['val'];
                $tpl_data['data'][$subproj]['C' . $center][$vl][$subcat] = $row['val'];
                $tpl_data['data']['Cat' . $subcat] += $row['val'];
                $tpl_data['data'][$subproj]['C' . $center][$subcat] += $row['val'];
                $tpl_data['data']['C' . $center][$vl][$subcat] += $row['val'];
                $tpl_data['data'][$subproj]['total'] += $row['val'];
                $tpl_data['data']['C' . $center][$subcat] += $row['val'];
                $tpl_data['data']['total'] += $row['val'];
            }

        }
        $smarty->assign($tpl_data);
        $html = $smarty->fetch("table_statistics.tpl");
        return $html;

        }


        function setup()
        {
            $DB =& Database::singleton();
            if (PEAR::isError($DB)) {
                return PEAR::raiseError("Could not connect to database: ".$DB->getMessage());
            }

            $subprojects = Utility::getSubprojectList(); 
            if(isset($_REQUEST['site']) && $_REQUEST['site'] != '') {
                $ExtraSite_Criteria = 'AND (c.CenterID IS NULL OR c.CenterID=' . $_REQUEST['site'] . ')';
                        }
                        else {
                        $ExtraSite_Criteria = '';
                        }

                        $range = $DB->pselectRow("SELECT max((YEAR(CURDATE())-YEAR(DoB) - (RIGHT(CURDATE(),5)<RIGHT(DoB,5)))) as max_age, 
                            min((YEAR(CURDATE())-YEAR(DoB) - (RIGHT(CURDATE(),5)<RIGHT(DoB,5)))) as min_age, 
                            AVG(((YEAR(CURDATE())-YEAR(DoB) - (RIGHT(CURDATE(),5)<RIGHT(DoB,5))))) as avg_age
                            FROM candidate c
                            WHERE PSCID NOT LIKE 'MTL9%'
                            AND c.Active = 'Y'
                            $ExtraSite_Criteria");
                        $this->tpl_data['min_age'] = $range['min_age'];
                        $this->tpl_data['max_age'] = $range['max_age'];
                        $this->tpl_data['avg_age'] = round($range['avg_age'], 2);
                        // ((YEAR(CURDATE())-YEAR(DoB) - (RIGHT(CURDATE(),5)<RIGHT(DoB,5)))) as age,
                        //AVG(SUM(age)) as avg_age

                        $this->tpl_data['anglo'] = $DB->pselectOne("SELECT count(*) from general_information gm where 7_language = 'english' and CommentID not like 'DDE%'");
                        $this->tpl_data['franco'] = $DB->pselectOne("SELECT count(*) from general_information gm where 7_language = 'french' and CommentID not like 'DDE%'"); 
                        $this->tpl_data['bilingual'] = $DB->pselectONE("SELECT count(*) from general_information gm where 7_language like 'english{@}french%' and CommentID not like 'DDE%'");
                        $this->tpl_data['other'] = $DB->pselectOne("SELECT count(*) from general_information gm where 7_language = 'other' and CommentID not like 'DDE%'"); 


                        $this->tpl_data['Subprojects'] = $subprojects;
                        $DB->select("SELECT s.subprojectid as rowid, 
                                COUNT(DISTINCT(c.PSCID)) as val 
                                FROM candidate as c LEFT JOIN session s ON (s.CandID=c.CandID) 
                                WHERE s.active='Y' 
                                AND s.CenterID <> '1'        
                                AND c.Active='Y' 
                                AND (s.Current_stage IN ('Visit', 'Screening')) 
                                AND COALESCE(s.Screening,'') NOT IN ('Failure', 'Withdrawal')
                                AND COALESCE(s.Visit,'') NOT IN ('Failure', 'Withdrawal')
                                $ExtraSite_Criteria
                                GROUP BY s.subprojectid", $result);
                        foreach($result as $row) {
                            //            $this->tpl_data['registered'][$row['rowid']]['visit'] = $row['val'];
                            //            $this->tpl_data['registered']['visittotal'] += $row['val'];
                        }

                        $visits = $DB->pselect("SELECT Visit_label from Visit_Windows"); 

                        $EL_pass = $DB->selectOne("Select count(DISTINCT(s.CandID)) from session s join candidate c on s.CandID = c.CandID where s.Visit = 'Pass' and Visit_label like '%EL%' and coalesce(s.active, 'Y')='Y' AND c.CenterID <> '1' and c.PSCID <> 'scanner' AND c.Active='Y'");
                        $EL_fail = $DB->selectOne("Select count(DISTINCT(s.CandID)) from session s join candidate c on s.CandID = c.CandID where (Visit in ('Failure', 'Withdrawal')) and Visit_label like '%EL%' and coalesce(s.active, 'Y')='Y' AND c.CenterID <> '1' and c.PSCID <> 'scanner' AND c.Active='Y'");
                        $EL_progress = $DB->selectOne("Select count(DISTINCT(s.CandID)) from session s join candidate c on s.CandID = c.CandID where Visit = 'In Progress' and Visit_label like '%EL%' and coalesce(s.active, 'Y')='Y' AND c.CenterID <> '1' and c.PSCID <> 'scanner' AND c.Active='Y'");
                        $this->tpl_data['registered']['EL_pass'] = $EL_pass;
                        $this->tpl_data['registered']['EL_fail'] = $EL_fail;
                        $this->tpl_data['registered']['EL_progress'] = $EL_progress;
                        $this->tpl_data['registered']['EL_total'] = $EL_progress + $EL_fail + $EL_pass;

                        $DB->select("SELECT s.subprojectid as rowid, count(DISTINCT(c.PSCID)) as val from candidate as c left join session s ON (s.CandID=c.CandID) WHERE coalesce(s.active, 'Y')='Y' AND c.CenterID <> '1' and c.PSCID <> 'scanner' AND c.Active='Y' AND s.Visit_label LIKE '%EN%'
                                $ExtraSite_Criteria group by s.subprojectid", $result);
                        foreach($result as $row) {
                            $this->tpl_data['registered'][$row['rowid']]['total'] = $row['val'];
                            $this->tpl_data['registered']['total'] += $row['val'];
                        }
                        //and coalesce(s.Visit_label, 'BL') in ('BL', 'F3', 'F12', 'F24') AND c.Active='Y' 

                        // Total, explicitly calculated instead of added in the loop to ensure there's no one double registered in 2 different cohorts
                        $DB->select("SELECT count(distinct(c.PSCID)) from candidate as c WHERE c.PSCID<>'scanner' AND c.CenterID<>'1' AND c.Active='Y' 
                                $ExtraSite_Criteria", $total);
                        if (PEAR::isError($total)) {
                            return PEAR::raiseError("DB Error: ".$total->getMessage());
                        }
                        list(,$total)=each($total[0]);
                        $Total_candidates = $total;
                        $this->tpl_data['Total_candidates'] = $Total_candidates;


                        // Number of T1 candidates scanned
                        /*        $DB->select("SELECT count(DISTINCT c.PSCID) as val, s.SubprojectID as rowid FROM flag f JOIN mri_parameter_form mp USING(CommentID) join session s ON (s.ID=f.SessionID) join candidate c ON (c.CandID=s.CandID) WHERE f.Test_name='mri_parameter_form'
                                  AND COALESCE(s.Screening,'') NOT IN ('Failure', 'Withdrawal')
                                  AND COALESCE(s.Visit,'') NOT IN ('Failure', 'Withdrawal')
                                  AND s.Active='Y' 
                                  AND c.Active='Y' 
                                  AND mp.T1_Scan_done='Complete'
                                  AND s.Current_stage <> 'Recycling Bin'
                                  $ExtraSite_Criteria
                                  GROUP BY s.SubprojectID", $result);
                        //    AND f.Administration <> 'None'*/
                        $DB->select("SELECT count(DISTINCT c.PSCID) as val, s.SubprojectID as rowid FROM session s join candidate c ON (c.CandID=s.CandID) WHERE s.Scan_done='Y'
                                AND COALESCE(s.Screening,'') NOT IN ('Failure', 'Withdrawal')
                                AND COALESCE(s.Visit,'') NOT IN ('Failure', 'Withdrawal')
                                AND s.Active='Y' 
                                AND c.Active='Y' 
                                AND s.Current_stage <> 'Recycling Bin'
                                $ExtraSite_Criteria
                                GROUP BY s.SubprojectID", $result);
                        foreach($result as $row) {
                            $this->tpl_data['scanned'][$row['rowid']]['complete'] = $row['val'];
                            $this->tpl_data['scanned']['complete'] += $row['val'];
                        }

                        $DB->select("SELECT count(DISTINCT c.PSCID) as val, s.SubprojectID as rowid FROM session s join candidate c ON (c.CandID=s.CandID) WHERE s.Visit_label like '%LP%'
                                AND COALESCE(s.Screening,'') NOT IN ('Failure', 'Withdrawal')
                                AND COALESCE(s.Visit,'') NOT IN ('Failure', 'Withdrawal')
                                AND s.Active='Y' 
                                AND c.Active='Y' 
                                AND s.Current_stage <> 'Recycling Bin'
                                $ExtraSite_Criteria
                                GROUP BY s.SubprojectID", $result);
                        foreach($result as $row) {
                            $this->tpl_data['LP'][$row['rowid']]['complete'] = $row['val'];
                            $this->tpl_data['LP']['complete'] += $row['val'];
                        }

                        // NUMBER OF CANDIDATES STATS TABLE
                        /*

                        // Adds a C to the start of the centerid, because that's how the
                        // template is looking for it. Exclude DCC and UofA
                        WHEN 'v6' THEN 'v06'
                        WHEN '12m' THEN 'v12'*/
                        $s = Utility::getSiteList();
                        //print "~~~~~~~~~~~~s";
                        //print_r($s);

                        //print "~~~~~~~~~~~~s";
                        $DB->select("SELECT CONCAT('C', CenterID) as ID, CenterID as NumericID, PSCArea as LongName, Name as ShortName FROM psc WHERE CenterID != '1'", $centers);
                        if(PEAR::isError($centers)) {
                            return PEAR::raiseError("DB Error: ".$centers->getMessage());
                        }
                        $this->tpl_data['Centers'] = $centers;
                        $this->tpl_data['Sites'] = array('' => 'All Sites');
                        foreach ($centers as $row) {
                            $this->tpl_data['Sites'][$row['NumericID']] = $row['LongName'];
                            if($_REQUEST['site'] == $row['NumericID']) {
                                $this->tpl_data['CurrentSite'] = array('ID' => $row['NumericID'], 'Name' => $row['LongName']);
                            }
                        }

                        $this->tpl_data['Subprojects'] = Utility::getSubprojectList(); 
                        $Visits = Utility::getVisitList();
                        $this->tpl_data['Visits'] = $Visits;

                        $instruments  = //array_merge(
                            array( '' => 'Recruit Gender Breakdown'//),
                            // Utility::getAllInstruments()
                            );


                        $this->tpl_data['scored_instruments'] = Utility::getScoredInstruments(); 
                        $this->tpl_data['all_instruments'] = Utility::getAllInstruments();
                        $instr = Utility::getAllInstruments();
                        $full_names = array();
                        foreach ($instr as $i=>$j) {
                            $full_name = $DB->pselectOne("SELECT Full_name from test_names where test_name = '$i'");
                            $full_names[$i] = $full_name;
                        }

                        $instruments2  = array_merge(
                                array( null=> 'Please select an instrument' ),
                                $full_names//Utility::getAllInstruments()
                                );
                        
                        //                        if(isset($_REQUEST['instrument2']) && $_REQUEST['instrument2'] != '') {
                        $Subcategories = array('Complete', 'Incomplete'); 
                        $DB->select("SELECT count(*) as val, 
                                f.Data_entry as Subcat, 
                                c.CenterID as CenterID, 
                                s.SubprojectID as SubprojectID,
                                CASE WHEN length(s.Visit_label) > 2 THEN SUBSTR(s.Visit_label, 4, 2) 
                                WHEN length(s.Visit_label) = 2 THEN s.Visit_label END as VLabel   
                                FROM session s JOIN candidate c ON (s.CandID=c.CandID)
                                JOIN flag f ON (f.SessionID=s.ID)
                                JOIN $_REQUEST[instrument2] i USING(CommentID)
                                WHERE s.Active='Y' AND
                                c.CenterID <> '1' AND f.Data_entry='Complete' AND
                                f.Administration='All' AND
                                f.CommentID NOT LIKE 'DDE%'
                                GROUP BY c.CenterID, SubprojectID, VLabel, Subcat
                                UNION
                                SELECT count(*) as val, 'Incomplete' as Subcat, 
                                c.CenterID as CenterID, 
                                s.SubprojectID as SubprojectID,
                                CASE WHEN length(s.Visit_label) > 2 THEN SUBSTR(s.Visit_label, 4, 2) 
                                WHEN length(s.Visit_label) = 2 THEN s.Visit_label END as VLabel 
                                FROM session s JOIN candidate c USING(CandID) 
                                JOIN flag f ON (f.SessionID=s.ID) 
                                JOIN $_REQUEST[instrument2] i USING(CommentID)
                                WHERE s.Active='Y' and s.CenterID <> 1
                                AND f.CommentID NOT LIKE 'DDE%' AND (f.Data_entry IS NULL OR f.Data_entry <> 'Complete')
                                GROUP BY c.CenterID, SubprojectID, VLabel, Subcat", &$result);
                        $this->tpl_data['InstrumentsTable'] = $this->render_stats_table("Data Entry Completion Status for $_REQUEST[instrument2]", $Subcategories, $Visits, "instrument2", $instruments2, $_REQUEST['instrument2'], $centers, $result, "data_entry");
                        //                      }
                        //CASE s.Visit_label
                        //WHEN 'EL' THEN 'EL'
                        //ELSE s.Visit_label END as VLabel
                        /*   } else {
                        /* $DB->select("SELECT c.CenterID as CenterID, 
                        s.SubprojectID as SubprojectID, 
                        s.Visit_label as VLabel,
                        c.gender as Subcat,
                        count(s.CandID) as val
                        FROM session s JOIN candidate c ON (s.CandID=c.CandID) 
                        WHERE s.active='Y' AND s.CenterID > '1' AND c.CenterID > '1'
                        AND ((s.Current_stage IN ('Visit', 'Screening')
                        AND s.SubprojectID IN (1, 2)) OR s.SubprojectID=3) 
                        AND COALESCE(s.Screening,'') NOT IN ('Failure', 'Withdrawal')
                        AND COALESCE(s.Visit,'') NOT IN ('Failure', 'Withdrawal')
                        GROUP BY c.CenterID, SubprojectID, VLabel, Subcat", &$result);*/
                        $Subcategories = array('Male', 'Female');
                        $DB->select("SELECT c.CenterID as CenterID,    
                                s.SubprojectID as SubprojectID,  
                                CASE WHEN length(s.Visit_label) > 2 THEN SUBSTR(s.Visit_label, 4, 2) 
                                WHEN length(s.Visit_label) = 2 THEN s.Visit_label END as VLabel,     
                                c.gender as Subcat,      
                                count(s.CandID) as val                  
                                FROM session s JOIN candidate c ON (s.CandID=c.CandID)                   
                                WHERE s.active='Y' AND s.CenterID > '1' AND c.CenterID > '1'                     
                                AND ((s.Current_stage IN ('Visit', 'Screening')))              
                                AND COALESCE(s.Visit,'') NOT IN ('Failure', 'Withdrawal')            
                                GROUP BY c.CenterID, SubprojectID, VLabel, Subcat", &$result);
                        //ORDER BY SubprojectID;

                        if (PEAR::isError($result)) {
                            return PEAR::raiseError("DB Error: ".$result->getMessage());
                        }
                        $this->tpl_data['RecruitsTable'] = $this->render_stats_table("Breakdown of Registered Candidates", $Subcategories, $Visits, "instrument", $instruments, '', $centers, $result, "demographics");
                        //  }



                        //---- BEHAVIORAL STATS -----
                        $sites = Utility::getSiteList(true, false); //array("2"=>"MTL");
                        $mri_data = array();

                        $DB->select("SELECT s.CenterID,
                                f.Data_Entry as Data_Entry,
                                CASE WHEN length(s.Visit_label) > 2 THEN SUBSTR(s.Visit_label, 4, 2) 
                                WHEN length(s.Visit_label) = 2 THEN s.Visit_label END as VLabel,   
                                COUNT(s.CandID) as val
                                FROM session s JOIN candidate c ON (s.CandID=c.CandID)
                                JOIN flag f ON (f.SessionID=s.ID)
                                WHERE 
                                s.Active='Y' 
                                AND c.Active='Y' 
                                AND s.Current_stage <> 'Recycling Bin'
                                AND f.CommentID NOT LIKE 'DDE%' 
                                GROUP by s.CenterID, VLabel, f.Data_Entry", 
                                $result);

                        foreach($result as $row) {
                            // Put some things into variables to make the lines shorter
                            // so that they don't wrap. Note that "c"(enter array) needs to 
                            // be a reference since we'll be modifying it.
                            $center = $row['CenterID'];
                            $vl = $row['VLabel'];
                            $c =& $this->tpl_data['behaviour']['C' . $center];

                            $c[$vl]['total'] += $row['val'];
                            $c['all']['total'] += $row['val'];
                            if($row['Data_Entry'] == 'Complete') {
                                $c[$vl]['complete'] += $row['val'];
                                $c['all']['complete'] += $row['val'];
                            }
                            if($c[$vl]['total'] != 0) {
                                $c[$vl]['percent'] = 
                                    floor($c[$vl]['complete'] / $c[$vl]['total']*100);
                            }
                            if($c['all']['total'] != 0) {
                                $c['all']['percent'] = 
                                    floor($c['all']['complete'] / $c['all']['total']*100);
                            }
                        }

                        $sites = Utility::getSiteList(true, false); //array("2"=>"MTL");
                        $this->tpl_data['DataEntryTable'] = $this->render_stats_table("Data Entry Statistics", $Subcategories, $Visits, "site", $sites, '', $centers, $result, "demographics");
                        // DDE STATS

                        $DB->select("SELECT s.CenterID, 
                                f.Data_Entry as Data_Entry, 
                                CASE WHEN length(s.Visit_label) > 2 THEN SUBSTR(s.Visit_label, 4, 2) 
                                WHEN length(s.Visit_label) = 2 THEN s.Visit_label END as VLabel,   
                                COUNT(s.CandID) as val
                                FROM session as s JOIN candidate as c ON (s.CandID=c.CandID) JOIN flag as f ON (f.SessionID=s.ID) 
                                WHERE s.Active='Y' 
                                AND c.Active='Y' 
                                AND s.Current_stage <> 'Recycling Bin'
                                AND f.CommentID LIKE 'DDE%' 
                                AND f.Data_Entry IS NOT NULL
                                GROUP BY s.CenterID, VLabel, f.Data_Entry ORDER BY c.PSCID;",
                                $result);
                        //s.Visit_label as VLabel,
                        //AND (f.Test_name NOT LIKE '%parameter%' 
                        foreach($result as $row) {
                            $center = $row['CenterID'];
                            $vl = $row['VLabel'];
                            $c =& $this->tpl_data['dde']['C' . $center];

                            $c[$vl]['total'] += $row['val'];
                            $c['all']['total'] += $row['val'];
                            if($row['Data_Entry'] == 'Complete') {
                                $c[$vl]['complete'] += $row['val'];
                                $c['all']['complete'] += $row['val'];
                            }
                            if($c[$vl]['total'] != 0) {
                                $c[$vl]['percent'] = 
                                    floor($c[$vl]['complete'] / $c[$vl]['total']*100);
                            }
                            if($c['all']['total'] != 0) {
                                $c['all']['percent'] = 
                                    floor($c['all']['complete'] / $c['all']['total']*100);
                            }
                        }

                        $MRISubcategories = array('Complete', 'Partial Run', 'No Scan'); 
                        $MRIOptions = array('T1' => 'T1', 
                                'FLAIR' => 'FLAIR',
                                'DTI64' => 'DTI64',
                                'Fieldmap_DTI' => 'Fieldmap_DTI',
                                'Fieldmap_BOLD' => 'Fieldmap_BOLD',
                                'BOLD_Encoding_Enrollment' => 'BOLD_Encoding_Enrolment', 
                                'BOLD_Retrieval_Enrollment' => 'BOLD_Retrieval_Enrolment', 
                                'BOLD_Resting' => 'BOLD_Resting', 
                                'BOLD_Encoding' => 'BOLD_Encoding', 
                                'GRE_T2_star' => 'GRE_T2_star',
                                'BOLD_Retrieval' => 'BOLD_Retrieval',
                                'ASL' => 'ASL',
                                );
                        if($_REQUEST['mri_type']) {
                            $MRI_Type = $_REQUEST['mri_type'];
                            $MRI_Type_Field = $_REQUEST['mri_type'] . "_Scan_Done";
                            $MRIHeader = "$MRI_Type Breakdown";
                            /*  if($_REQUEST['mri_type'] == 'T1') {
                                $MRI_Type_Field = "T1_Scan_Done='Complete'";// and T2_Scan_Done='Complete'";
                                $MRIHeader = "T1 Complete Breakdown";
                                $CaseStatement = "
                                CASE($MRI_Type_Field)
                                WHEN True then 'Complete'
                                WHEN False Then 'Incomplete'
                                ELSE 'Incomplete'
                                END";
                                $MRISubcategories = array('Complete', 'Incomplete');
                                } else {*/
                            $CaseStatement = "
                                CASE($MRI_Type_Field)
                                WHEN 'Partial' THEN 'Partial Run'
                                WHEN 'No' THEN 'No Scan'
                                ELSE $MRI_Type_Field
                                END";
                            //  }*/
                        } else {
                            $MRI_Type_Field = 'T1_Scan_Done';
                            $MRI_Type = 'T1';
                            $MRIHeader = "T1 Scan Done Breakdown";
                            $CaseStatement = "
                                CASE($MRI_Type_Field)
                                WHEN 'Partial' THEN 'Partial Run'
                                WHEN 'No' THEN 'No Scan'
                                ELSE $MRI_Type_Field
                                END";
                        }
                        $scan_done = 'T1_Scan_done';
                        $DB->select("SELECT s.SubprojectID, 
                                c.CenterID, 
                                CASE WHEN length(s.Visit_label) > 2 THEN SUBSTR(s.Visit_label, 4, 2) 
                                WHEN length(s.Visit_label) = 2 THEN s.Visit_label END as VLabel, 
                                $CaseStatement as Subcat,
                                COUNT(*) as val 
                                FROM mri_parameter_form m JOIN flag f USING (CommentID) 
                                JOIN session s ON (f.SessionID=s.ID) 
                                JOIN candidate c ON (c.CandID=s.CandID) 
                                WHERE s.Current_stage <> 'Recycling Bin' 
                                AND s.Active='Y'
                                AND c.Active='Y'
                                AND m.CommentID NOT LIKE 'DDE%'
                                GROUP BY Subcat, s.SubprojectID, c.CenterID, VLabel", &$result);
                        //  AND f.Administration <> 'None'
                        //  AND m.Administration = 'All'
                        // lower(s.Visit_label) as VLabel,
                        //AND m.$scan_done = 'Complete' OR m.$scan_done = 'Partial'
                        $M_Visits = Utility::getVisitList(); 
                        $this->tpl_data['MRI_Done_Table'] = $this->render_stats_table($MRIHeader, $MRISubcategories, $M_Visits, "mri_type", $MRIOptions, $MRI_Type, $centers, $result, "mri");
                        /*
                           $DB->select("SELECT s.SubprojectID, 
                           c.CenterID, 
                           CASE s.Visit_label,
                           COUNT(*) as val 
                           FROM mri_parameter_form m JOIN flag f USING (CommentID) 
                           JOIN session s ON (f.SessionID=s.ID) 
                           JOIN candidate c ON (c.CandID=s.CandID) 
                           WHERE T1_Scan_Done='Complete' 
                           AND s.Current_stage <> 'Recycling Bin' 
                           AND f.Administration <> 'None'
                           AND s.Cancelled='N'
                           AND s.Active='Y'
                           GROUP BY s.SubprojectID, c.CenterID, s.Visit_label;", 
                           $result);*/
                        foreach($result as $row) {
                            $center = $row['CenterID'];
                            $cohort = $row['SubprojectID'];
                            $vl = $row['VLabel'];
                            $c =& $this->tpl_data['mri_total'][$cohort]['C' . $center];

                            $c[$vl] += $row['val'];
                            $this->tpl_data['mri_total']['C' . $center][$vl]['total'] += $row['val'];
                            $this->tpl_data['mri_total'][$cohort]['total'] += $row['val'];
                            $this->tpl_data['mri_total']['total'] += $row['val'];

                        }


                        //*************THIS CODE IS DUPLICATED**************


                        // MRI INTEGRITY STATS 
                        // MRI parameter form is completed, but nothing in tarchive
                        $DB->select("SELECT COUNT(distinct f.CommentID) as val, 
                                s.CenterID as CenterID
                                FROM flag f JOIN session s ON (f.SessionID=s.ID) 
                                LEFT JOIN mri_parameter_form m ON (m.CommentID=f.CommentID)
                                LEFT JOIN tarchive t ON (s.CandID=MID(t.PatientName, 9, 6) AND MID(t.PatientName, 16, 7)=s.Visit_label)
                                LEFT JOIN candidate c ON (s.CandID=c.CandID)
                                WHERE f.CommentID NOT LIKE 'DDE%' 
                                AND f.Test_name='mri_parameter_form' 
                                and t.TarchiveID IS NULL
                                AND s.Active='Y' 
                                AND t.TarchiveID IS NULL 
                                AND (m.T1_Scan_done IS NULL OR m.T1_Scan_done <> 'No')
                                AND s.CenterID <> 1
                                GROUP BY s.CenterID", $result);
                        //LEFT JOIN tarchive t ON (s.CandID=MID(t.PatientName, 9, 6) AND MID(t.PatientName, 16, 7)=s.Visit_label)
                        //LEFT JOIN tarchive t ON (s.CandID=MID(t.PatientName, 9, 6))
                        //  and f.Administration <> 'None'
                        //  AND f.Data_entry='Complete'
                        foreach($result as $row) {
                            $this->tpl_data['mri_errors'][$row['CenterID']]['no_tarchive'] = $row['val'];
                        }

                        // MRI parameter form completed, but nothing in browser
                        $DB->select("SELECT s.CenterID as CenterID, 
                                COUNT(distinct f.CommentID) as val
                                FROM mri_parameter_form m LEFT JOIN flag f ON (f.CommentID=m.CommentID)
                                LEFT JOIN session s ON (s.ID=f.SessionID) 
                                LEFT JOIN files fi ON (fi.SessionID=f.SessionID) 
                                WHERE (m.DTI64_Scan_done <> 'No' 
                                    OR m.T1_Scan_done <> 'No') 
                                AND fi.FileID IS NULL 
                                AND s.Active='Y' 
                                AND s.CenterID <> 1
                                GROUP by s.CenterID;", $result);
                        //OR m.T2_Scan_done <> 'No' 
                        // AND f.Data_entry = 'Complete'
                        foreach($result as $row) {
                            $this->tpl_data['mri_errors'][$row['CenterID']]['no_browser'] = $row['val'];
                        }

                        // MRI Browser populated, but no MRI parameter form completed.
                        $DB->select("SELECT s.CenterID as CenterID, COUNT(distinct s.ID) as val
                                FROM files LEFT JOIN session s ON (files.SessionID=s.ID)
                                LEFT JOIN flag f on (f.SessionID=s.ID
                                    AND f.Test_name='mri_parameter_form' 
                                    AND f.CommentID NOT LIKE 'DDE%') 
                                LEFT JOIN mri_parameter_form mpf ON (mpf.CommentID=f.CommentID)
                                LEFT JOIN candidate c ON (c.CandID=s.CandID)
                                WHERE s.Active='Y' 
                                AND (f.ID IS NULL OR f.Data_entry <> 'Complete' OR f.Data_entry IS NULL) 
                                AND c.Active = 'Y'
                                AND c.PSCID <> 'scanner'
                                AND s.CenterID <> 1
                                GROUP BY s.CenterID", $result);
                        foreach($result as $row) {
                            $this->tpl_data['mri_errors'][$row['CenterID']]['no_parameter'] = $row['val'];
                        }


                        // TOP MRI TABLE

                        // Below this has not been optimized. It's kind of ugly.
                        foreach($centers as $center) {
                            $id = $center['NumericID'];
                            $name = $center['ShortName'];
                            //$name = $center['LongName'];
                            // -------- MRI STATS---------------

                            $DB->select("SELECT COUNT(s.CandID) FROM session as s, psc as p, candidate as c WHERE c.CandID=s.CandID AND s.Active='Y' AND s.CenterID=p.CenterID  AND s.Scan_done='Y' AND s.CenterID={$id} ORDER BY s.CandID;", $result24);
                            if (PEAR::isError($result24)) {
                                return PEAR::raiseError("DB Error: ".$result24->getMessage());
                            }
                            list(,$result24)=each($result24[0]);
                            $claimed_count = $result24;

                            $DB->select("SELECT COUNT(s.CandID) FROM mri_parameter_form as pf, session as s, flag as f, psc as p, candidate as c WHERE f.CommentID=pf.CommentID AND s.ID=f.SessionID AND c.CandID=s.CandID AND s.Active='Y' AND s.CenterID=p.CenterID AND pf.Data_entry_completion_status='Complete' AND s.CenterID={$id} ORDER BY p.Name;", $result25);
                            if (PEAR::isError($result25)) {
                                return PEAR::raiseError("DB Error: ".$result25->getMessage());
                            }
                            list(,$result25)=each($result25[0]);
                            $forms_count = $result25;
                            $three_scans = $DB->selectOne("SELECT count(distinct CandID) FROM session vEN join flag fEN ON (fEN.SessionID=vEN.ID and Test_name='mri_parameter_form' AND CommentID NOT LIKE 'DDE%') join mri_parameter_form mEN ON (fEN.CommentID=mEN.CommentID) 
                                    WHERE vEN.Active='Y' AND vEN.Visit_label LIKE '%EN%' and mEN.T1_Scan_Done='Complete'
                                    AND vEN.CenterID='{$id}'");

                            $mri_data[] = array('name' => $name,  'claimed_count' => $claimed_count, 'forms_count' => $forms_count);

                            // AND EXISTS (SELECT 'x' FROM session v12 join flag f12 ON (f12.SessionID=v12.ID and Test_name='mri_parameter_form' AND CommentID NOT LIKE 'DDE%') join mri_parameter_form m12 ON (f12.CommentID=m12.CommentID)
                            //               WHERE v12.Active='Y' AND v12.Cancelled='N' AND v12.Visit_label='v12' AND v06.CandID=v12.CandID AND m12.T1_Scan_Done='Complete') 
                            //  AND EXISTS (SELECT 'x' FROM session v24 join flag f24 ON (f24.SessionID=v24.ID and Test_name='mri_parameter_form' AND CommentID NOT LIKE 'DDE%') join mri_parameter_form m24 ON (f24.CommentID=m24.CommentID)
                            //                WHERE v24.Active='Y' AND v24.Cancelled='N' AND v24.Visit_label='v24' AND v06.CandID=v24.CandID and m24.T1_Scan_Done='Complete') 
                        }

                        // $MultiTimepoint = $DB->pselect("SELECT psc.PSCArea as Center, SUM(Three_T1_done) as T1, SUM(Three_DTI_Done) as DTI, SUM(Three_All_done) as Three_All_done FROM 
                        //          (SELECT c.CenterID, COUNT(DISTINCT c.CandID)," .
                        //SUM(Three_T2_Done) as T2 ,
                        /* This essentially does COUNT(T1_Scan_done='Complete'), but because of the way COUNT(expr) works, 
                         * we need to make sure that anything that isn't 'Complete' is evaluated as NULL (not false), hence
                         * the crazy CASE statement. The different count statements Do v06, v06+v12, v06+v12+v24, all 3 for T2, all
                         * three for DTI, and all three for T1+T2+DTI. The outer select statement sums up all the groupings, to get
                         * a final scalar value.
                         */

                        /*  "COUNT(DISTINCT CASE (COALESCE(mpf06.T1_Scan_done, 'No')='Complete') WHEN true THEN c.CandID ELSE null END) as v06_Done, 
                            FROM candidate c JOIN session v06 ON (c.CandID=v06.CandID AND v06.Visit_label LIKE '%EN%' and v06.Active='Y' and v06.Current_stage <> 'Recycling Bin') 
                            JOIN flag f06 ON (f06.SessionID=v06.ID and f06.Test_name='mri_parameter_form' AND f06.CommentID NOT LIKE 'DDE%') 
                            JOIN mri_parameter_form mpf06 ON (f06.CommentID=mpf06.CommentID) 
                            WHERE     c.Active='Y' AND c.PSCID  not like 'dcc%'  and c.PSCID <> 'scanner' 
                            GROUP BY c.CenterID) breakdown JOIN psc ON (breakdown.CenterID=psc.CenterID) WHERE psc.CenterID <> 1 GROUP BY psc.Name ORDER BY psc.CenterID", array()); */

                        // COUNT(DISTINCT CASE (COALESCE(mpf12.T2_Scan_done, 'No')='Complete' AND COALESCE(mpf06.T2_Scan_done, 'No')='Complete' 
                        //           AND COALESCE(mpf24.T2_Scan_done, 'No')='Complete') WHEN true THEN c.CandID ELSE null END) as Three_T2_done, 
                        // AND COALESCE(mpf12.T2_Scan_done, 'No')='Complete' AND COALESCE(mpf06.T2_Scan_done, 'No')='Complete' 
                        //  AND COALESCE(mpf24.T2_Scan_done, 'No')='Complete' 

                        $scans = array('T1_Scan_done', 'FLAIR_Scan_done', 'DTI64_Scan_done', 'Fieldmap_DTI_Scan_done', 'Fieldmap_BOLD_Scan_done', 'BOLD_Resting_Scan_done', 'GRE_T2_star_Scan_done', 'ASL_Scan_done');
                        $sum = 0;
                        $sum_files = 0;
                        $count = array();
                        $total = array('Name' => 'Total', 'T1' => '0', 'FLAIR' => 0, 'DTI64' => 0, 'Fieldmap_DTI'=>0, 'Fieldmap_BOLD'=>0, 'BOLD_Resting'=>0, 'GRE_T2_star'=>0, 'ASL'=>0, 'All' => 0);
                        $scans_inserted = array('Name' => 'Total', 'T1' => '0', 'FLAIR' => 0, 'DTI64' => 0, 'Fieldmap_DTI'=>0, 'Fieldmap_BOLD'=>0, 'BOLD_Resting'=>0, 'GRE_T2_star'=>0, 'ASL'=>0, 'All' => 0);
                        $count_pass = array('Name' => 'Total', 'T1' => '0', 'FLAIR' => 0, 'DTI64' => 0, 'Fieldmap_DTI'=>0, 'Fieldmap_BOLD'=>0, 'BOLD_Resting'=>0, 'GRE_T2_star'=>0, 'ASL'=>0, 'All' => 0);
                        $total_files = array('Name' => 'Total', 'T1' => '0', 'FLAIR' => 0, 'DTI64' => 0, 'Fieldmap_DTI'=>0, 'Fieldmap_BOLD'=>0, 'BOLD_Resting'=>0, 'GRE_T2_star'=>0, 'ASL'=>0, 'All' => 0);
                        $total_pass = array('Name' => 'Total', 'T1' => '0', 'FLAIR' => 0, 'DTI64' => 0, 'Fieldmap_DTI'=>0, 'Fieldmap_BOLD'=>0, 'BOLD_Resting'=>0, 'GRE_T2_star'=>0, 'ASL'=>0, 'All' => 0);

                        foreach (Utility::getSiteList() as $site) {
                            $row = array(null=>"");
                            if ($site != 'DCC') {
                                $row['Center'] = $site;
                                $sum = 0;
                                $sum_files = 0;
                                foreach ($scans as $s) {
                                    $type = preg_replace('/_Scan_done/', '', $s);
                                    $count = $DB->pselectRow("SELECT $s,  psc.Name as Center, COUNT(DISTINCT c.CandID) as count FROM candidate c 
                                            JOIN session s ON (c.CandID=s.CandID and s.Active='Y' and s.Current_stage <> 'Recycling Bin') 
                                            JOIN flag f ON (f.SessionID=s.ID and f.Test_name='mri_parameter_form' AND f.CommentID NOT LIKE 'DDE%') 
                                            JOIN mri_parameter_form m ON (f.CommentID=m.CommentID)  
                                            JOIN psc on c.CenterID = psc.CenterID
                                            WHERE     c.Active='Y' AND c.PSCID  not like 'dcc%'  
                                            AND c.PSCID <> 'scanner' 
                                            AND psc.Name = '$site' 
                                            AND m.$s = 'Complete' 
                                            GROUP BY c.CenterID ORDER BY c.CenterID");
                                    if (empty($count))
                                        $count['count'] = 0;
                                    $row[$type] = $count['count'];
                                    $sum += $row[$type];
                                    //print_r($count);
                                }
                                // 

                                //foreach ($MultiTimepoint as $row) 
                                $this->tpl_data['mri_all_scans_done'][] = array(
                                        'Name' => $row['Center'],
                                        'T1' => $row['T1'],
                                        'FLAIR' => $row['FLAIR'],
                                        'DTI64' => $row['DTI64'],
                                        'Fieldmap_DTI' => $row['Fieldmap_DTI'],
                                        'Fieldmap_BOLD' => $row['Fieldmap_BOLD'],
                                        'BOLD_Resting' => $row['BOLD_Resting'],
                                        'GRE_T2_star' => $row['GRE_T2_star'],
                                        'ASL' => $row['ASL'],
                                        'All' => $sum
                                        );
                                $total['T1'] += $row['T1'];
                                $total['FLAIR'] += $row['FLAIR'];
                                $total['DTI64'] += $row['DTI64'];
                                $total['Fieldmap_DTI'] += $row['Fieldmap_DTI'];
                                $total['Fieldmap_BOLD'] += $row['Fieldmap_BOLD'];
                                $total['BOLD_Resting'] += $row['BOLD_Resting'];
                                $total['GRE_T2_star'] += $row['GRE_T2_star'];
                                $toal['ASL'] += $row['ASL'];
                                $total['All'] += $sum;

                                $files = $DB->pselect("select m.Scan_type as type, count(*) as c, 
                                                                CASE WHEN length(s.Visit_label) > 2 THEN SUBSTR(s.Visit_label, 4, 2) 
                                                                WHEN length(s.Visit_label) = 2 THEN s.Visit_label END as VLabel
                                                                from files f join mri_scan_type m on m.ID = f.AcquisitionProtocolID 
                                                                join session s on f.sessionID = s.ID join psc on s.CenterID = psc.CenterID 
                                                                where s.Active = 'Y' and psc.Name = '$site' group by m.Scan_type");
                                $pass = $DB->pselect("select count(mriQCStatus) as count_pass, scan_type as type, 
                                                                CASE WHEN length(s.Visit_label) > 2 THEN SUBSTR(s.Visit_label, 4, 2) 
                                                                WHEN length(s.Visit_label) = 2 THEN s.Visit_label END as VLabel
                                                                from psc p join session s using(CenterID) join files f on s.ID = f.SessionID 
                                                                join mri_scan_type m on f.AcquisitionProtocolID=m.ID 
                                                                where mriQCStatus = 'Pass' and p.Name = '$site' group by scan_type");
                                /*$this->tpl_data['mri_all_scans_inserted'][] = array( 
                                        'Name'  =>$site,
                                        'T1'    =>100, 
                                        'FLAIR' =>0,
                                        'DTI64' =>0,
                                        'Fieldmap_DTI'=>0, 
                                        'Fieldmap_BOLD'=>0, 
                                        'BOLD_Resting'=>0,   
                                        'GRE_T2_star'=>0,                                    
                                        'ASL'=>0                                    
                                        );

                                $this->tpl_data['count_pass'][] = array( 
                                        'Name'  =>$site,
                                        'T1'    =>0, 
                                        'FLAIR' =>0,
                                        'DTI64' =>0,
                                        'Fieldmap_DTI'=>0, 
                                        'Fieldmap_BOLD'=>0, 
                                        'BOLD_Resting'=>0,   
                                        'GRE_T2_star'=>0,                                    
                                        'ASL'=>0                                    
                                        );*/

                                $mappings = array('T1'=>'adniT1', 'FLAIR'=>'FLAIR', 'DTI64'=>'DTI', 'Fieldmap_BOLD'=>'Fieldmap', 'Fieldmap_DTI'=>'Fieldmap', 'BOLD_Resting'=>'Resting', 'GRE_T2_star'=>'greT2star', 'ASL'=>'ASL');
                                //foreach($mappings as $k=>$v) {
                                // } 
                                foreach ($files as $file) {
                                        $scans_inserted['Name'] = $site;
                                    //$total_files[
                                    if ($file['type'] == 'adniT1') { 
                                        $scans_inserted['T1'] = $file['c'];
                                        $total_files['T1'] += $file['c'];
                                        $sum_files += $file['c'];
                                    }
                                    if ($file['type'] == 'FLAIR') {
                                        $scans_inserted['FLAIR'] = $file['c'];
                                        $total_files['FLAIR'] += $file['c'];
                                        $sum_files += $file['c'];
                                    }
                                    if ($file['type'] == 'DTI') {
                                        //  $this->tpl_data['mri_all_scans_inserted'][]['DTI64'] = $file['c'];
                                        $scans_inserted['DTI64'] = $file['c'];
                                        $total_files['DTI64'] += $file['c'];
                                        $sum_files += $file['c'];
                                    }
                                    if ($file['type'] == 'Fieldmap') {
                                        //  $this->tpl_data['mri_all_scans_inserted'][]['Fieldmap_BOLD'] = $file['c'];
                                        if ($file['VLabel'] == 'EN') {
                                            $scans_inserted['Fieldmap_DTI'] = $file['c'];
                                            $total_files['Fieldmap_DTI'] += $file['c'];
                                        } else {
                                            $scans_inserted['Fieldmap_BOLD'] = $file['c'];
                                            $total_files['Fieldmap_BOLD'] += $file['c'];
                                        }
                                        $sum_files += $file['c'];
                                    }   
                                    if ($file['type'] == 'Resting') {
                                        // $this->tpl_data['mri_all_scans_inserted'][]['BOLD_Resting'] = $file['c'];
                                        $scans_inserted['BOLD_Resting'] = $file['c'];
                                        $total_files['BOLD_Resting'] += $file['c'];
                                        $sum_files += $file['c'];
                                    }
                                    if ($file['type'] == 'greT2star') {
                                        // $this->tpl_data['mri_all_scans_inserted'][]['GRE_T2_star'] = $file['c'];
                                        $scans_inserted['GRE_T2_star'] = $file['c'];
                                        $total_files['GRE_T2_star'] += $file['c'];
                                        $sum_files += $file['c'];
                                    }
                                    if ($file['type'] == 'ASL') {
                                        // $this->tpl_data['mri_all_scans_inserted'][]['GRE_T2_star'] = $file['c'];
                                        $scans_inserted['ASL'] = $file['c'];
                                        $total_files['ASL'] += $file['c'];
                                        $sum_files += $file['c'];
                                    }
                                }

                                $sum_pass = 0;
                                foreach ($pass as $p) {
                                    $count_pass['Name'] = $site;
                                    if ($p['type'] == 'adniT1') { 
                                        $count_pass['T1'] = $p['count_pass'];
                                        $total_pass['T1'] += $p['count_pass'];
                                        $sum_pass += $p['count_pass'];
                                    }
                                    if ($p['type'] == 'FLAIR') {
                                        $count_pass['FLAIR'] = $p['count_pass'];
                                        $total_pass['FLAIR'] += $p['count_pass'];
                                        $sum_pass += $p['count_pass'];
                                    }
                                    if ($p['type'] == 'DTI') {
                                        $count_pass['DTI64'] = $p['count_pass'];
                                        $total_pass['DTI64'] += $p['count_pass'];
                                        $sum_pass += $p['count_pass'];
                                    }
                                    if ($p['type'] == 'Fieldmap') {
                                        if ($p['VLabel'] == 'EN') {
                                            $count_pass['Fieldmap_DTI'] = $p['count_pass'];
                                            $total_pass['Fieldmap_DTI'] += $p['count_pass'];
                                        } else {
                                            $count_pass['Fieldmap_BOLD'] = $p['count_pass'];
                                            $total_pass['Fieldmap_BOLD'] += $p['count_pass'];
                                        }
                                        $sum_pass += $p['count_pass'];
                                    }   
                                    if ($p['type'] == 'Resting') {
                                        $count_pass['BOLD_Resting'] = $p['count_pass'];
                                        $total_pass['BOLD_Resting'] += $p['count_pass'];
                                        $sum_pass += $p['count_pass'];
                                    }
                                    if ($p['type'] == 'greT2star') {
                                        $count_pass['GRE_T2_star'] = $p['count_pass'];
                                        $total_pass['GRE_T2_star'] += $p['count_pass'];
                                        $sum_pass += $p['count_pass'];
                                    }
                                    if ($p['type'] == 'ASL') {
                                        $count_pass['ASL'] = $p['count_pass'];
                                        $total_pass['ASL'] += $p['count_pass'];
                                        $sum_pass += $p['count_pass'];
                                    }
                                }
                            }
                        }
                        $scans_inserted['All'] = $sum_files; 
                        $count_pass['All'] = $sum_pass; 
                        $total_files['All'] = $sum_files; 
                        $total_pass['All'] = $sum_pass; 

//                        $this->tpl_data['mri_all_scans_done'][] = $total;
                        $this->tpl_data['mri_all_scans_inserted'][] = $scans_inserted;
                        $this->tpl_data['count_pass'][] = $count_pass;

                        $this->tpl_data['mri_total_scans_done'][] = $total;
                        $this->tpl_data['mri_total_scans_inserted'] = $total_files;
                        $this->tpl_data['total_pass'] = $total_pass;

                        $this->tpl_data['mri_data'] = $mri_data;


                        //MRI Feedback
                        $feedback_comments = $DB->pselect("SELECT m.scan_type, fp.Comment, count(f.PredefinedCommentID) as count 
                                                        from mri_scan_type m join files fi on m.ID = fi.AcquisitionProtocolID 
                                                        join feedback_mri_comments f on fi.FileID=f.FileID join feedback_mri_predefined_comments fp on f.PredefinedCommentID = fp.PredefinedCommentID 
                                                        WHERE f.SessionID IS NULL 
                                                        AND f.PredefinedCommentID = '4' OR f.PredefinedCommentID = '6' OR f.PredefinedCommentID = '8' OR f.PredefinedCommentID = '9' OR f.PredefinedCommentID = '36' 
                                                        GROUP BY f.PredefinedCommentID, m.scan_type"); 
                        //            $new_feedback = array(array());
                        $comments = array();
                        //print_r($feedback_comments);
                        foreach ($feedback_comments as $f=>$g)
                        {
                            //print "</br>";
                            if (!array_key_exists($g['Comment'], $comments)) {
                                $comments[$g['Comment']] = array('T1'=>0, 'FLAIR'=>0, '64 DTI'=>0, 'DTI Fieldmap'=>0, 'BOLD Fieldmap'=>0, 'Resting BOLD'=>0, 'GRE T2*'=>0, 'ASL'=>0, 'All'=>0);
                            }
                            if ($g['scan_type'] == 'adniT1') 
                                $comments[$g['Comment']]['T1'] += $g['count'];
                            if ($g['scan_type'] == 'DTI') 
                                $comments[$g['Comment']]['64 DTI'] += $g['count'];
                            if ($g['scan_type'] == 'FLAIR')
                                $comments[$g['Comment']]['FLAIR'] += $g['count'];
                            if ($g['scan_type'] == 'Fieldmap') {
                                    $comments[$g['Comment']]['DTI Fieldmap'] += $g['count'];
                                    $comments[$g['Comment']]['BOLD Fieldmap'] += $g['count'];
                            }		
                            if ($g['scan_type'] == 'Resting')  
                                $comments[$g['Comment']]['Resting BOLD'] += $g['count'];
                            if ($g['scan_type'] == 'greT2star')  
                                $comments[$g['Comment']]['GRE T2*'] += $g['count'];
                            if ($g['scan_type'] == 'ASL') 
                                $comments[$g['Comment']]['ASL'] += $g['count'];
                            //			else
                            //				$comments[$g['Comment']][$g['scan_type']] += $g['count'];
                            $comments[$g['Comment']]['All'] += $g['count'];

                            if ($g['scan_type'] == 'adniT1') 
                                $new_feedback['T1'][$g['Comment']] = $g['count'];
                            elseif ($g['scan_type'] == 'DTI') 
                                $new_feedback['64 DTI'][$g['Comment']] = $g['count'];
                            elseif ($g['scan_type'] == 'Fieldmap') { 
                                $new_feedback['DTI Fieldmap'][$g['Comment']] = $g['count'];
                                $new_feedback['BOLD Fieldmap'][$g['Comment']] = $g['count'];
                            }
                            elseif ($g['scan_type'] == 'Resting')  
                                $new_feedback['Resting BOLD'][$g['Comment']] = $g['count'];
                            elseif ($g['scan_type'] == 'greT2star')  
                                $new_feedback['GRE T2*'][$g['Comment']] = $g['count'];
                            else
                                $new_feedback[$g['scan_type']][$g['Comment']] = $g['count'];
                            //foreach($g as $comment=>$count) {
                            //$new_feedback[$g['Comment']] = $g['count'];
                            //$this->tpl_data['mri_all_scans_done'][] = array(    
                            //}
                            foreach($mappings as $label=>$field) {
                                if (!array_key_exists($new_feedback, $label))
                                    $new_feedback[$label] = 0;
                            }

                        }
                        //print_r($new_feedback);
                        //print_r($comments);
                        $this->tpl_data['feedback_mri_comments'] = $comments;

    } // End function


} // End class
?>

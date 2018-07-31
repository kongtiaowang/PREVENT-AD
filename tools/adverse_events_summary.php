<?php

/*

This script is for importing/replacing our existing adverse_events table
and (re)creating data into the new adverse_events_summary table

Needs severe refactoring. Code turned out this way because requirements
changed over 9000 times

*/

require_once __DIR__ . "/../../tools/generic_includes.php";

$config =& NDB_Config::singleton();
$db =& Database::singleton();

// truncate adverse_events_summary
$truncate = "truncate adverse_events_summary";
$clearance = $db->run($truncate);

// "major" visit labels
$major = array("EN", "BL", "FU");

// select all the adverse_events to parse through
$query = "select * from adverse_events join flag using (commentid) join session on (session.id=flag.sessionid) where adverse_events.commentid not like 'DDE%' and candid!=702711 and candid!=998877 and candid!=576695 and candid!=175961 and candid in (select distinct candid from session where (visit_label='PREBL00' or visit_label='NAPBL00') and (current_stage='Visit' or current_stage='Approval')) and session.visit_label not like 'POI%' order by candid";
$results = $db->pselect($query, array());

// for each ae, ordered by candid, select "major" visits of candid where date_visit is not null and date_visit > date_onset order by date_visit asc
foreach ($results as $key => $value) {

    for ($i = 1; $i <= 90; $i++) {
        $onset_var = "$i" . "_start_date_date";
        $end_var = "$i" . "_end_date_date";
        $date_onset = $value["{$onset_var}"];
        if (is_null($date_onset)) { continue; }
        $date_end = $value["{$end_var}"];
        $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and date_visit is not null and date_visit>='$date_onset' and (visit_label like '%EN%' or visit_label like '%BL%' or visit_label like '%FU12%' or visit_label like '%FU24%' or visit_label like '%FU36%' or visit_label like '%FU48%' or visit_label like '%FU60%') and visit_label not like 'MCI%' and visit_label not like 'POI%' and visit_label not like '%AE%' order by date_visit asc";
        $closest_session_ID = "";
        $closest_session_date = "";
        $closest_sessions = $db->pselect($query, array());
        $duration = null;
        if (count($closest_sessions) > 1 && $closest_sessions[0]['date_visit'] == $closest_sessions[1]['date_visit']) {
            if (count($closest_sessions) > 2 && $closest_sessions[0]['date_visit'] == $closest_sessions[1]['date_visit'] && $closest_sessions[0]['date_visit'] == $closest_sessions[2]['date_visit']) {
//if somehow 3 sessions with same date
                echo $value['CandID'] . " new case with 3 major visit labels with same date of visit! $closest_sessions[0]['ID'] & $closest_sessions[1]['ID'] & $closest_sessions[2]['ID']\n";
//            } elseif ((strpos($closest_sessions[0]['visit_label'], 'CA') !== false && strpos($closest_sessions[1]['visit_label'], 'WA') !== false) || (strpos($closest_sessions[0]['visit_label'], 'WA') !== false && strpos($closest_sessions[1]['visit_label'], 'CA') !== false)) {
//take POIWA when POIWA and POICA same date
//                $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='POIWA" . substr($closest_sessions[0]['visit_label'], -2) . "'";
//                $closest_sessions = $db->pselect($query, array());
//            } elseif (strpos($closest_sessions[0]['visit_label'], 'POI') !== false || in_array(substr($closest_sessions[0]['visit_label'], 3, 4), $major)) {
//visits switching from one to POI labels
//                $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='" . $closest_sessions[0]['visit_label'] . "'";
//                $closest_sessions = $db->pselect($query, array());
//            } elseif (strpos($closest_sessions[1]['visit_label'], 'POI') !== false || in_array(substr($closest_sessions[1]['visit_label'], 3, 4), $major)) {
//visits switching from POI to another label
//                $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='" . $closest_sessions[1]['visit_label'] . "'";
//                $closest_sessions = $db->pselect($query, array());
//visits switching from major to another label
            } elseif (in_array(substr($closest_sessions[0]['visit_label'], 3, 2), $major) && !in_array(substr($closest_sessions[1]['visit_label'], 3, 2), $major)) {echo 'wtf';
                $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='" . $closest_sessions[0]['visit_label'] . "'";
                $closest_sessions = $db->pselect($query, array());
            } elseif (in_array(substr($closest_sessions[1]['visit_label'], 3, 2), $major) && !in_array(substr($closest_sessions[0]['visit_label'], 3, 2), $major)) {echo 'wtf2';
                $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='" . $closest_sessions[1]['visit_label'] . "'";
                $closest_sessions = $db->pselect($query, array());
            } elseif ($value['CandID'] == 211391 && $closest_sessions[0]['date_visit'] == '2013-09-27') {
//specific case
                $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='NAPEN00'";
                $closest_sessions = $db->pselect($query, array());
            } elseif ($value['CandID'] == 853177 && $closest_sessions[0]['date_visit'] == '2015-04-28') {
//specific case
                $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='PREBL00'";
                $closest_sessions = $db->pselect($query, array());
//            } elseif ((strpos($closest_sessions[0]['visit_label'], 'MCIEN00') !== false && strpos($closest_sessions[1]['visit_label'], 'MCIBL00') !== false) || (strpos($closest_sessions[0]['visit_label'], 'MCIBL00') !== false && strpos($closest_sessions[1]['visit_label'], 'MCIEN00') !== false)) {
//MCIEN and MCIBL same date
//                $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='MCIBL00'";
//                $closest_sessions = $db->pselect($query, array());
            } else {
print_r($closest_sessions);
                echo $value['CandID'] . " new case with 2 major visit labels with same date of visit! $closest_sessions[0]['ID'] & $closest_sessions[1]['ID']\n";
            }
        } elseif (count($closest_sessions) == 0) {
            //checking minors
            $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and date_visit is not null and date_visit>='$date_onset' and (visit_label like '%LP%' or visit_label like '%01' or visit_label like '%03' or visit_label like '%06' or visit_label like '%09' or visit_label like '%15' or visit_label like '%18' or visit_label like '%21' or visit_label like '%25' or visit_label like '%30' or visit_label like '%42' or visit_label like '%54') and visit_label not like 'POI%' and visit_label not like 'MCI%' order by date_visit asc";
            $closest_sessions = $db->pselect($query, array());
            if (count($closest_sessions) > 1 && $closest_sessions[0]['date_visit'] == $closest_sessions[1]['date_visit']) {
                if ((strpos($closest_sessions[0]['visit_label'], 'TL01') !== false && strpos($closest_sessions[1]['visit_label'], 'LA01') !== false) || (strpos($closest_sessions[0]['visit_label'], 'LA01') !== false && strpos($closest_sessions[1]['visit_label'], 'TL01') !== false)) {
//case where TL01 and LA01 same date
                    $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='NAPTL01'";
                    $closest_sessions = $db->pselect($query, array());
                } else {
                    echo $value['CandID'] . " matching visit dates amongst minor visit labels! $closest_sessions[0]['visit_label'] & $closest_sessions[1]['visit_label']\n";
                }
            }
//maybe TODO during refactoring: if count > 1 then recurse?
        }

    if (count($closest_sessions) == 0) {
        //last case scenario where there are no visits equal to or after the AE, look for the last visit
        $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and date_visit is not null and date_visit>='$date_onset' and visit_label not like '%AE%' and visit_label not like 'POI%' and visit_label not like 'MCI%' order by date_visit asc";
        $lastcase = $db->pselect($query, array());
        if (count($lastcase) == 0) {
            $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and date_visit is not null and date_visit<='$date_onset' and visit_label not like '%AE%' and visit_label not like 'POI%' and visit_label not like 'MCI%'  order by date_visit desc";
            $closest_sessions = $db->pselect($query, array());
            if (count($closest_sessions) > 2 && $closest_sessions[0]['date_visit'] == $closest_sessions[1]['date_visit'] && $closest_sessions[0]['date_visit'] == $closest_sessions[2]['date_visit']) {
                echo $value['CandID'] . " new case with lastcase visit labels with same date of visits! $closest_sessions[0]['ID'] & $closest_sessions[1]['ID'] & $closest_sessions[2]['ID']\n";
            } elseif (count($closest_sessions) > 1 && $closest_sessions[0]['date_visit'] == $closest_sessions[1]['date_visit']) {
//                if ((strpos($closest_sessions[0]['visit_label'], 'CA') !== false && strpos($closest_sessions[1]['visit_label'], 'WA') !== false) || (strpos($closest_sessions[0]['visit_label'], 'WA') !== false && strpos($closest_sessions[1]['visit_label'], 'CA') !== false)) {
//                    $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='POIWA" . substr($closest_sessions[0]['visit_label'], -2) . "'";
//                    $closest_sessions = $db->pselect($query, array());
//                } elseif (strpos($closest_sessions[0]['visit_label'], 'POI') !== false || in_array(substr($closest_sessions[0]['visit_label'], 3, 4), $major)) {
//                    $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='" . $closest_sessions[0]['visit_label'] . "'";
//                    $closest_sessions = $db->pselect($query, array());
//                } elseif (strpos($closest_sessions[1]['visit_label'], 'POI') !== false || in_array(substr($closest_sessions[1]['visit_label'], 3, 4), $major)) {
//                    $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='" . $closest_sessions[1]['visit_label'] . "'";
//                    $closest_sessions = $db->pselect($query, array());
//                } elseif ((strpos($closest_sessions[0]['visit_label'], 'MCIEN00') !== false && strpos($closest_sessions[1]['visit_label'], 'MCIBL00') !== false) || (strpos($closest_sessions[0]['visit_label'], 'MCIBL00') !== false && strpos($closest_sessions[1]['visit_label'], 'MCIEN00') !== false)) {
//                    $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='MCIBL00'";
//                    $closest_sessions = $db->pselect($query, array());
//                }
                if (in_array(substr($closest_sessions[0]['visit_label'], 3, 2), $major) && !in_array(substr($closest_sessions[1]['visit_label'], 3, 2), $major)) {
                    $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='" . $closest_sessions[0]['visit_label'] . "'";
                    $closest_sessions = $db->pselect($query, array());
                } elseif (in_array(substr($closest_sessions[1]['visit_label'], 3, 2), $major) && !in_array(substr($closest_sessions[0]['visit_label'], 3, 2), $major)) {
                    $query = "select ID, date_visit, visit_label, Current_stage from session where candid={$value['CandID']} and visit_label='" . $closest_sessions[1]['visit_label'] . "'";
                    $closest_sessions = $db->pselect($query, array());
                }
//print_r($closest_sessions);                echo $value['CandID'] . " new case with lastcase visit labels with same date of visits! $closest_sessions[0]['ID'] & $closest_sessions[1]['ID']\n";
            }
        } else {
            echo $value['CandID'] . " there are still visits after this AE, this case was not caught on earlier criteria\n";
        }
    }

        $closest_session_ID = $closest_sessions[0]['ID'];
        $closest_session_date = $closest_sessions[0]['date_visit'];
        $earlier = new DateTime($value["{$onset_var}"]);
        if (!empty($value["{$end_var}"])) {
            $later = new DateTime($value["{$end_var}"]);
            $duration = $later->diff($earlier)->format("%a") + 1;
        }

        if (is_null($closest_session_ID)) {
            echo $value['CandID'] . " tried all possibilities for $date_onset\n";
        }
//        if ($closest_sessions[0]['Current_stage'] == "Recycling Bin") {
//            echo $value['CandID'] . " {$closest_sessions[0]['visit_label']} is Recycling Bin for AE #{$i} startdate " . $value["{$i}_start_date_date"] . "\n";
//        }

        $set = array('SessionID'=>$closest_session_ID, 'CandID'=>$value['CandID'], 'AE_description'=>$value["{$i}_event"], 'DateOnset'=>$value["{$i}_start_date_date"] , 'DateEnd'=>$value["{$i}_end_date_date"], 'Duration'=>$duration, 'Severity'=>$value["{$i}_severity"], 'Serious'=>$value["{$i}_SAE"], 'Relationship'=>$value["{$i}_relationship"], 'ActionTaken'=>$value["{$i}_action"]);
        $db->insert('adverse_events_summary',$set);
    }

}


?>

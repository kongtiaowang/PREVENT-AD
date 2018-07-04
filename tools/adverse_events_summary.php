<?php

/*

This script is for importing/replacing our existing adverse_events table
and (re)creating data into the new adverse_events_summary table

*/

require_once "../../tools/generic_includes.php";

$config =& NDB_Config::singleton();
$db =& Database::singleton();

//4. check if there's a visit with same date => flag
//5. compare ae label with linked visit label => flag
//6. populate visit_label column

// truncate adverse_events_summary
$truncate = "truncate adverse_events_summary";
$clearance = $db->run($truncate);

// select *
$query = "select * from adverse_events join flag using (commentid) join session on (session.id=flag.sessionid) where candid!=702711 and candid!=998877 and candid!=576695 and candid!=175961 order by candid";
$results = $db->pselect($query, array());

// for each ae, ordered by candid, select visits of candid where date_visit is not null and date_visit > date_onset order by date_visit asc
foreach ($results as $key => $value) {

    for ($i = 1; $i <= 90; $i++) {
        $onset_var = "$i" . "_start_date_date";
        $end_var = "$i" . "_end_date_date";
        $date_onset = $value["{$onset_var}"];
        if (is_null($date_onset)) { continue; }
        $date_end = $value["{$end_var}"];
        $query = "select ID, date_visit from session where candid={$value['CandID']} and date_visit is not null and date_visit>='$date_onset' and (visit_label like '%EN%' or visit_label like '%BL%' or visit_label like '%FU12%' or visit_label like '%FU24%' or visit_label like '%FU36%' or visit_label like '%FU48%' or visit_label like '%POI%') order by date_visit asc";
        $closest_session_ID = "";
        $closest_session_date = "";
        $closest_sessions = $db->pselect($query, array());
        $duration = "";
//        print_r($closest_sessions); die();
        if (count($closest_sessions) == 0) {
            echo $value['CandID'] . " has 0 sessions that can be linked";
        }
        if (count($closest_sessions) > 1 && $closest_sessions[0]['date_visit'] == $closest_sessions[1]['date_visit']) {
            echo "double visit date found for session IDs: $closest_sessions[0]['ID'] & $closest_sessions[1]['ID']";
        } else {
            $closest_session_ID = $closest_sessions[0]['ID'];
            $closest_session_date = $closest_sessions[0]['date_visit'];
            $earlier = new DateTime($value["{$onset_var}"]);
            $later = new DateTime($value["{$end_var}"]);
            $duration = $later->diff($earlier)->format("%a") + 1;
        }

        $set = array('SessionID'=>$closest_session_ID, 'CandID'=>$value['CandID'], 'AE_description'=>$value["{$i}_event"], 'DateOnset'=>$value["{$i}_start_date_date"] , 'DateEnd'=>$value["{$i}_end_date_date"], 'Duration'=>$duration, 'Severity'=>$value["{$i}_severity"], 'Serious'=>$value["{$i}_SAE"], 'Relationship'=>$value["{$i}_relationship"], 'ActionTaken'=>$value["{$i}_action"]);
        $db->insert('adverse_events_summary',$set);
    }

}

?>

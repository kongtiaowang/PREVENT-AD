<?php

/*

This script is for importing/replacing our existing adverse_events table
and inserting data into the new adverse_events_summary table

*/

require_once "../../tools/generic_includes.php";

$config =& NDB_Config::singleton();
$db =& Database::singleton();

$table = 'adverse_events_summary';

$query = "select * from adverse_events_summary";
$results = $db->pselect($query, array());

foreach ($results as $key => $value) {

    print_r($value);
    die();

    $query = "select ID from session where candid={$value['CandID']} order by ABS( DATEDIFF( Date_visit, {$value['DateOnset']} ) ) limit 1 ";
    $closest_session = $db->pselect($query, array());

    $set = array('SessionID'=>$closest_session);
    $where = array('ID'=>$value['ID']);
    $db->update($table, $set, $where);

}

?>

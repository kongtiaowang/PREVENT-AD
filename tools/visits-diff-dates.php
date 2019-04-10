<?php

echo "Running " . basename(__FILE__) . "\n";

require_once "../../tools/generic_includes.php";

$config =& NDB_Config::singleton();
$db =& Database::singleton();

$candidates = $db->pselect("SELECT CandID FROM candidate WHERE CandID!=702711 AND CandID!=576695 AND CandID!=175961 AND CandID!=998877", array());

echo "\nExcluding visits after 2017-11-27, excluding MCI/YNG/CTL/POI, excluding AE00, excluding AP00/AP01/AP02, excluding TI00, excluding EC00, excluding same date for TL01+LA01\n";
foreach ($candidates as $key => $value) {
    $visitlist = $db->pselect("SELECT Visit_label, Date_visit FROM session WHERE CandID={$value['CandID']} AND Visit_label not like 'MCI%' and Visit_label not like 'YNG%' and Visit_label not like 'CTL%' and Visit_label not like 'POI%' and Visit_label not like '%AE00' and Visit_label not like '%AP0%' and Visit_label not like '%TI00' and Visit_label not like '%EC00' and Date_visit IS NOT NULL AND Date_visit<='2017-11-27' AND session.CandID!=702711 AND session.CandID!=576695 AND session.CandID!=175961 AND session.CandID!=998877 ORDER BY Date_visit asc", array());
    if (count($visitlist) === 1) {
        continue;
    }

    $tempvl = "";
    $tempdate = "";
    foreach ($visitlist as $v) {
        if ($tempdate !== $v['Date_visit']) {
            $tempvl = $v['Visit_label'];
            $tempdate = $v['Date_visit'];
        } else {
            //same date exceptions.
            //211391 NAPEN00&PREFU12 same date but NAPEN00 Administration=None, so should be ok to skip ahead even though NAPEN00 comes before PREFU12
            if (($value['CandID'] != 853177 && $tempvl !== "PREEN00" && $v['Visit_label'] !== "PREBL00") && ($value['CandID'] != 211391 && $tempvl !== "NAPEN00" && $v['Visit_label'] !== "PREFU12") && (strpos($tempvl, 'TL01') === false && strpos($v['Visit_label'], 'LA01') === false) && (strpos($v['Visit_label'], 'TL01') === false && strpos($tempvl, 'LA01') === false)) {
                $pscid = $db->pselectOne("SELECT PSCID FROM candidate WHERE CandID={$value['CandID']}", array());
                print("Visits $tempvl and {$v['Visit_label']} with same date {$v['Date_visit']} found for $pscid!\n");//print_r($visitlist);die();
            }
        }
    }
}

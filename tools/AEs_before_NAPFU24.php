<?php

require_once '../../tools/generic_includes.php';

$DB = Database::singleton();

$candidates_candids = $DB->pselect("SELECT DISTINCT candid FROM participant_status_history WHERE naproxen_ITT='yes' AND candid!=702711", array());

$count = 0;
foreach ($candidates_candids as $candid) {
    $NAPFU24date = "";
    $NAPFU24date = $DB->pselectOne("SELECT Date_visit FROM session WHERE candid={$candid['candid']} AND visit_label='NAPFU24'", array());
    if (!empty($NAPFU24date)) {
        $candidates_NAPFU24[$candid['candid']] = $NAPFU24date;
    } else {
        $count = $count + 1;
        $candidates_NAPFU24[$candid['candid']] = "";
    }
    $pscid = $DB->pselectOne("SELECT pscid FROM candidate WHERE candid={$candid['candid']}",array());
    $mapped_candidates[$pscid] = $candid['candid'];
}

ksort($mapped_candidates);
foreach ($mapped_candidates as $pscid => $candid) {
    $RA[$pscid] = $candidates_NAPFU24[$candid];
}
print_r($RA);

echo "Total " . count($candidates_candids) . " candidates, $count missing NAPFU24\n";

echo "\nGenerating results...\n";
echo "PSCID\tVisit\tDescription\tStartDate\tStartDateAccuracy\tEndDate\tEndDateAccuracy\tDuration\tSeverity\tSerious\tRelationship\tActionTaken\tPrefTerm\tSystemOrgan\n";
foreach ($mapped_candidates as $pscid => $candid) {
    for ($i=1; $i<91; $i++) {
        if (!empty($candidates_NAPFU24[$candid])) {
            $result = $DB->pselect("SELECT substring(adverse_events.commentid,7,7) as pscid,visit_label,{$i}_event,UCASE(DATE_FORMAT({$i}_start_date_date, '%d%b%Y')), {$i}_start_date_accuracy, IFNULL(UCASE(DATE_FORMAT({$i}_end_date_date, '%d%b%Y')),''), {$i}_end_date_accuracy, IFNULL(DATEDIFF({$i}_end_date_date,{$i}_start_date_date)+1,''), {$i}_severity, {$i}_SAE, {$i}_relationship, {$i}_action, PT_DESCRIPTION as PrefTerm, SOC_DESCRIPTION as SystemOrgan from adverse_events join meddra_pt on (adverse_events.{$i}_meddra_pt=meddra_pt.PT_ID) join meddra_soc on (adverse_events.{$i}_meddra_soc=meddra_soc.SOC_ID) join flag using (commentid) join session on (session.id=flag.sessionid) where adverse_events.commentid not like 'DDE%' and {$i}_start_date_date!='0000-00-00' and {$i}_start_date_date<='{$candidates_NAPFU24[$candid]}' having pscid='{$pscid}'", array());
            foreach($result as $key=>$value) {
                $rez = implode("\t", str_replace(array("\n", "\t", "\r"), '', $value));
                echo $rez . "\n";
            }
        } else {
            $result = $DB->pselect("SELECT substring(adverse_events.commentid,7,7) as pscid,visit_label,{$i}_event,UCASE(DATE_FORMAT({$i}_start_date_date, '%d%b%Y')), {$i}_start_date_accuracy, IFNULL(UCASE(DATE_FORMAT({$i}_end_date_date, '%d%b%Y')),''), {$i}_end_date_accuracy, IFNULL(DATEDIFF({$i}_end_date_date,{$i}_start_date_date)+1,''), {$i}_severity, {$i}_SAE, {$i}_relationship, {$i}_action, PT_DESCRIPTION as PrefTerm, SOC_DESCRIPTION as SystemOrgan from adverse_events join meddra_pt on (adverse_events.{$i}_meddra_pt=meddra_pt.PT_ID) join meddra_soc on (adverse_events.{$i}_meddra_soc=meddra_soc.SOC_ID) join flag using (commentid) join session on (session.id=flag.sessionid) where adverse_events.commentid not like 'DDE%' and {$i}_start_date_date!='0000-00-00' having pscid='{$pscid}'", array());
            foreach($result as $key=>$value) {
                $rez = implode("\t", str_replace(array("\n", "\t", "\r"), '', $value));
                echo $rez . "\n";
            }
        }
    }
}

?>

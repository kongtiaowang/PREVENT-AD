<?php

require_once '../../tools/generic_includes.php';

$DB = Database::singleton();

$candidates_candids = $DB->pselect("SELECT DISTINCT candid FROM participant_status_history WHERE naproxen_ITT='yes' AND candid!=702711", array());
$candidates_pscids = $DB->pselect("SELECT DISTINCT pscid FROM candidate WHERE candid IN (SELECT DISTINCT candid FROM participant_status_history WHERE naproxen_ITT='yes') AND pscid!='MTL0000'", array());

$count = 0;
foreach ($candidates_candids as $candid) {
    $NAPFU24date = null;
    $NAPFU24date = $DB->pselectOne("SELECT Date_visit FROM session WHERE candid={$candid['candid']} AND visit_label='NAPFU24'", array());
    if (!empty($NAPFU24date)) {
        echo $candid['candid'] . " " . $NAPFU24date . "\n";
    } else {
        echo $candid['candid'] . "\n";
        //$count = $count + 1;
    }

}
echo $count;
die();
for ($i=1; $i<51; $i++) {
                        
    $result = $DB->pselect("SELECT substring(adverse_events.commentid,7,7) as pscid,visit_label,{$i}_event from adverse_events join flag using (commentid) join session on (session.id=flag.sessionid) where adverse_events.commentid not like 'DDE%' order by pscid");
    foreach($result as $key=>$value) {
        $rez = implode(',', $value);
        echo $rez . "\n";
    }
}




?>

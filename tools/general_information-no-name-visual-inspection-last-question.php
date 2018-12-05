<?php
require_once "../../tools/generic_includes.php";

$config =& NDB_Config::singleton();
$db =& Database::singleton();

$results = $db->pselect("SELECT PSCID, visit_label, other_preventad_family_specify FROM general_information join flag using (commentID) join session on (session.id=flag.sessionid) join candidate using (candid) WHERE other_preventad_family_specify is not null and other_preventad_family_specify!=''", array());

echo "\nI don't usually include DDEs but I think in this case it's important to include it.\n\n";
echo "PSCID|visit_label|other_preventad_family_specify\n";
foreach ($results as $r) {
    echo $r['PSCID'] . "|" . $r['visit_label'] . "|" . $r['other_preventad_family_specify'] . "\n";
}

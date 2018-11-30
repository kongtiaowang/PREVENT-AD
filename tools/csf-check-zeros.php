<?php

require_once "../../tools/generic_includes.php";

$config =& NDB_Config::singleton();
$db =& Database::singleton();

//from import_biomarkers.php
$fields = array_keys(array('ELISA_tau'=>'', 'ELISA_b_amyloid'=>'', 'ELISA_final_b_amyloid1_42'=>'', 'ELISA_amyloid_final_date'=>'', 'ELISA_ptau'=>'', 'ELISA_date'=>'', 'ELISA_NFL'=>'', '6plex_ApoAI'=>'', '6plex_ApoAII'=>'', '6plex_ApoB'=>'', '6plex_ApoCII'=>'', '6plex_ApoCIII'=>'', '6plex_ApoE'=>'', '6plex_date'=>'', 'EGF'=>'', 'Eotaxin'=>'', 'G_CSF'=>'', 'GM_CSF'=>'', 'IFN_alpha_2'=>'', 'IFNy'=>'', 'IL_10'=>'', 'IL_12P40'=>'', 'IL_12P70'=>'', 'IL_13'=>'', 'IL_15'=>'', 'IL_17'=>'', 'IL_1RA'=>'', 'IL_1alpha'=>'', 'IL_1beta'=>'', 'IL_2'=>'', 'IL_3'=>'', 'IL_4'=>'', 'IL_5'=>'', 'IL_6'=>'', 'IL_7'=>'', 'IL_8'=>'', 'IP_10'=>'', 'MCP_1'=>'', 'MIP_1alpha'=>'', 'MIP_1beta'=>'', 'TNF_alpha'=>'', 'TNF_beta'=>'', 'VEGF'=>'', '29_plex_date'=>'', 'Abeta34'=>'', 'Abeta34_date'=>'', 'Abeta40'=>'', 'synuclein'=>'', 'date_synuclein'=>''));
echo "\n";

$LP = $db->pselect("SELECT * FROM LP JOIN flag USING (CommentID) JOIN session ON (session.ID=flag.sessionID) JOIN candidate USING (CandID)", array());

foreach ($LP as $l) {

  foreach ($fields as $f) {
//echo $f;
    if ($l["$f"] == "0") {

      echo $l['PSCID'] . " has field $f with value " . $l["$f"] . "\n";

    }

  }

}

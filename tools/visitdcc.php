<?php

/**
 * QC checks script
 */
/*
require_once "/var/www/neurodb/vendor/autoload.php";
// load the client
set_include_path(get_include_path().":/var/www/neurodb/project/libraries:var/www/neurodb/php/libraries:");
ini_set('default_charset', 'utf-8');
require_once 'NDB_Client.class.inc';

$client = new NDB_Client;
$client->makeCommandLine();
$client->initialize("/var/www/neurodb/project/config.xml");
*/
require_once "../../tools/generic_includes.php";


// create DB object
$DB =& Database::singleton();


print "----------------------------------------------------\r\n";

$query = "SELECT ID,candid,visit_label,visit,submitted from session where submitted='N' and visit_label not like '%phantom%' and candid!=702711 and candid!=576695 and candid!=175961 and candid!=998877 and visit_label not like 'CTL%' and visit_label not like 'MCI%' and visit_label not like '%AE%'"; //visit='Pass'
$results = $DB->pselect($query, array());
foreach ($results as $result) {
 $candid = $result['candid'];
 $query = "SELECT pscid from candidate where candid=:cid";
 $pscid = $DB->pselectOne($query, array("cid"=>$result['candid']));
 $visit_label = $result['visit_label'];
 $query = "SELECT test_name, data_entry from flag where sessionid=:sid";
 $results2 = $DB->pselect($query, array("sid"=>$result['ID']));
 $data_entry = true;
 $instruments = "";
 foreach ($results2 as $result) {
  if ($result['data_entry'] != 'Complete') {
   $data_entry = false;
   $instruments .= $result['test_name'] . " ";
  }
 }
 if ($data_entry == true) {
  echo "\npscid: " . $pscid . " candid: " . $candid . " visit: " . $visit_label . " may be eligible for send to DCC.\n";
 } else {
  echo "\npscid: " . $pscid . " candid: " . $candid . " visit: " . $visit_label . " not eligible for send to DCC because: " . "\n";
  echo "data entry in progress for instruments: " . $instruments . "\n";
 }
}

?>


<?php


set_include_path(get_include_path().":../libraries:../../php/libraries:");
require_once "NDB_Client.class.inc";

$client = new NDB_Client();
$client->makeCommandLine();
$client->initialize('../config.xml');

$DB =& Database::singleton();


$reviews_done = $DB->pselect("SELECT CommentID, Review_Done from final_radiological_review where Review_Done = '1'");
//print_r($reviews_done);

foreach ($reviews_done as $r) {
    echo $r['CommentID'] . "\n";
    $setArray = array("Administration"=>"All", "Data_entry"=>"Complete");
    $whereArray = array("CommentID"=>$r['CommentID']);
    $success = $DB->update("flag", $setArray, $whereArray);
    if (PEAR::isError($success)) {
        fwrite(STDERR, "Failed to update completion status, DB Error: " . $success->getMessage()."\n");
        return false;
    } else {
        echo "Update successful\n";
    }

}
?>

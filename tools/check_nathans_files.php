<?php
require_once "../../tools/generic_includes.php";

$fixedLines = file("/tmp/nathan.csv");
$fields = array();
$thisField = array();
$table = '';

$mappings = array(
		"Tau"=>"tau",
		"b-amyloid"=>"b_amyloid",
		"pTau"=>"ptau",
		);

$counter = 0;
$commentID = "";
$candID = "";
$PSCID = "";
$sessionID = "";
$visit = "";


for( $i = 0; $i < sizeof($fixedLines); $i++ )
{
	if ($i == 0)
	{
		$key = explode(",", $fixedLines[$i]);

		for ($j = 0; $j < sizeof($key); $j++)
		{
			$field = $key[$j];
			$thisField[$field] = "";
		}
	}

	else
	{
		$fieldNum = 0;
		$data = explode(",", $fixedLines[$i]);


		foreach ($thisField as $key=>$value)
		{
			if (preg_match("/^\"/", $data[$fieldNum]) && preg_match("/\"$/", $data[$fieldNum])) {
				$data[$fieldNum] = preg_replace("/\"/", "", $data[$fieldNum]);
			}

			if (preg_match("/'/", $data[$fieldNum])) {
				$data[$fieldNum] = preg_replace("/'/", "\'", $data[$fieldNum]);
			}

			$thisField[$key] = $data[$fieldNum];
			$fieldNum++;
		}

		foreach ($thisField as $key=>$value)
		{

			if ($key == 'ID') {
				$counter ++;
				$PSCID = trim($thisField[$key]);
				echo "-------count: " . $counter ."\n";
				echo "-------PSCID: " . $PSCID . "\n";
			}

			if (trim($key) == 'FILE SYSTEM')
			{
                                        $visit = null;
				if (trim($thisField["$key"]) == 'missing')
					$visit = 'missing';
				elseif(trim($thisField["$key"]) == 'tarchive/2019')
					$visit = '/data/preventAD/data/tarchive/2019/';
                                elseif(trim($thisField["$key"]) == 'incoming & tarchive')
                                        $visit = '/data/preventAD/data/tarchive/';
                                elseif(trim($thisField["$key"]) == 'tarchive')
                                        $visit = '/data/preventAD/data/tarchive/';
                                elseif(trim($thisField["$key"]) == 'incoming')
                                        $visit = '/data/incoming/data/incoming/';

				echo "Visit: " . $thisField[$key] . "\n";
			}

                }

echo exec('ls ' . $visit . '*' . $PSCID . '* | wc -l');
echo "\n";
/*
			$config =& NDB_Config::singleton();
			$db =& Database::singleton();

			$candID = $db->pselectOne("SELECT CandID from candidate where PSCID =:pid", array("pid"=>$PSCID)); 
			$sessionID = $db->pselectOne("SELECT ID from session where CandID =:cid and Visit_label =:visit", array('cid'=>$candID, 'visit'=>$visit));
                        if (empty($sessionID)) {
                                $visit = str_replace("NAP", "PRE", $visit);
                                $sessionID = $db->pselectOne("SELECT ID from session where CandID =:cid and Visit_label =:visit", array('cid'=>$candID, 'visit'=>$visit));
                        }
                        if (empty($sessionID)) {
                                $visit = str_replace("PRELP", "POICA", $visit);
                                $sessionID = $db->pselectOne("SELECT ID from session where CandID =:cid and Visit_label =:visit", array('cid'=>$candID, 'visit'=>$visit));
                        }

                        if (empty($sessionID)) {
                                $visit = str_replace("POICA", "YNGLP", $visit);
                                $sessionID = $db->pselectOne("SELECT ID from session where CandID =:cid and Visit_label =:visit", array('cid'=>$candID, 'visit'=>$visit));
                        }

                        if (empty($sessionID)) {
                                $visit = str_replace("YNGLP", "MCILP", $visit);
                                $sessionID = $db->pselectOne("SELECT ID from session where CandID =:cid and Visit_label =:visit", array('cid'=>$candID, 'visit'=>$visit));
                        }

                        if (empty($sessionID)) {
                                $visit = str_replace("MCILP", "CTLLP", $visit);
                                $sessionID = $db->pselectOne("SELECT ID from session where CandID =:cid and Visit_label =:visit", array('cid'=>$candID, 'visit'=>$visit));
                        }

			if (empty($sessionID)) {
				echo "Error: Failed to update for PSCID " . $PSCID . " for Visit " . $visit . "\n";continue;//die();
			}
			$commentID = $db->pselectOne("SELECT CommentID from flag where sessionID=:sid and test_name = 'LP' and CommentID not like 'DDE%'", array('sid'=>$sessionID));
			$DDE_commentID = $db->pselectOne("SELECT CommentID from flag where sessionID=:sid and test_name = 'LP' and CommentID like 'DDE%'", array('sid'=>$sessionID));
			print "CommentID: " . $commentID ."\n";

$insertData
			$where = array('CommentID'=>$commentID);
			$where2 = array('CommentID'=>$DDE_commentID);

			//populate fields in LP form
			if (!empty($sessionID) && !empty($commentID)) {
				$success = $DB->update($table, $insertData, $where);
				echo "Updated!\n";
			}
			else {
				echo "Does not exist\n";

			}

			//populate DDE fields in LP form
			if (!empty($sessionID) && !empty($DDE_commentID)) {
				$success2 = $DB->update($table, $insertData, $where2);
				echo "DDE updated!\n";
			}
			else {
				echo "DDE does not exist\n";
			}
*/


	}
}

?>

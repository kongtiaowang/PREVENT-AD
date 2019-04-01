<?php

require_once '../../tools/generic_includes.php';

$NUMBER_OF_CANDIDATES_TO_CREATE = 20;

$factory = NDB_Factory::singleton();
$db      = $factory->database();

$idx = 1;
while ($idx <= $NUMBER_OF_CANDIDATES_TO_CREATE) {

  $candidate      = new Candidate();
  $candidateID    = Candidate::_generateCandID();
  $candidatePSCID = Candidate::_generatePSCID('CONP');

  $setArray = array(
    'CandID'          => $candidateID,
    'CenterID'        => 2,
    'PSCID'           => $candidatePSCID,
    'DoB'             => NULL,
    'EDC'             => NULL,
    'Gender'          => NULL,
    'Date_active'     => date('Y-m-d'),
    'Date_registered' => date('Y-m-d'),
    'Entity_type'     => 'Human',
  );

  $db->insert('candidate', $setArray);

  $idx++;
}

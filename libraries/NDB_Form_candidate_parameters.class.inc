<?php
require_once "NDB_Form.class.inc";

/**
 * Candidate Parameter form
 * @package main
 */
class NDB_Form_candidate_parameters extends NDB_Form
{
    function _hasAccess()
    {
        // create user object
        $user =& User::singleton();
        if(PEAR::isError($user)) {
            return PEAR::raiseError("User Error: ".$user->getMessage());
        }

        // check that the $candID is passed b/c the profile needs to be opened
        if ($this->identifier != $_REQUEST['candID']) {
            return PEAR::raiseError("NDB_Form_candidate_parameters::_access: Candidate Profile Error (".$_REQUEST['candID']."): ");
        }

        $candidate =& Candidate::singleton($this->identifier);
        if (PEAR::isError($candidate)) {
            return PEAR::raiseError("Candidate Error ($this->identifier): ".$candidate->getMessage());
        }

        // check user permissions
        return ($user->getData('CenterID') == $candidate->getData('CenterID'));
    }

    function _getDefaults()
    {
        $DB =& Database::singleton();
        //Get the default values
        //$DB->select("SELECT parameter_candidate.ParameterTypeID, Value, SourceField FROM parameter_candidate, parameter_type WHERE CandID='".$this->identifier."'",&$value_results);
        $value_results = $DB->pselect("SELECT SourceField FROM parameter_type pt JOIN parameter_type_category_rel ptcr on pt.ParameterTypeID = ptcr.ParameterTypeID JOIN parameter_type_category ptc on ptcr.ParameterTypeCategoryID=ptc.ParameterTypeCategoryID WHERE ptc.Name = 'Candidate Parameters' AND pt.Name != 'candidate_treatment' AND pt.Name != 'participant_status'");

        foreach($value_results AS $vresult){
            $val = $DB->pselectOne("SELECT ".$vresult['SourceField']." from candidate where CandID = $this->identifier");
//            $defaults[$vresult['SourceField']."_PTID_".$vresult['ParameterTypeID']]=$vresult['Value'];
            $defaults[$vresult['SourceField']."_CandID_".$this->identifier]=$val; //result['Value'];
        }
        return $defaults;
    }

    function _process($values)
    {
        if(!is_array($values) || count($values) ==0) {
            return true;
        }

        $DB =& Database::singleton();
        $user =& User::singleton();

        // using candidate_parameter_edit permission to only allow edits to Mother tongue
        if ($user->hasPermission('candidate_parameter_edit') && !$user->hasPermission('candidate_edit')) {
           $tmp['Mother_tongue_CandID_' . $this->identifier] = $values['Mother_tongue_CandID_' . $this->identifier];
           $values = $tmp;
        }
        elseif (!$user->hasPermission('candidate_edit')) {
            return;
        }
        //delete old values
//        $DB->delete("parameter_candidate", array("CandID"=>$this->identifier));

        //insert new values
        while(list($key, $value)=each($values)){
            $parts = explode('_CandID', $key);
            $field = $parts[0];
            if ($field == 'DoB') {
                if ($value['M'] < 10 && strlen($value['M']) === 1)
                    $value['M'] = '0' . $value['M'];
                if ($value['d'] < 10 && strlen($value['d']) === 1)
                    $value['d'] = '0' . $value['d'];
                $value = $value['Y']."-".$value['M']."-".$value['d'];
            }
            
            $old = $DB->pselectOne("SELECT $field from candidate where CandID = $this->identifier");

/*            $set="";
            $set['ParameterTypeID']=$parts[2];//str_replace("PTID_","",$key);
            $set['CandID']=$this->identifier;
            $set['Value']=$value;
            $set['InsertTime']=time();
            $DB->insert("parameter_candidate", $set);
            unset($set);*/

            $set = array("CandID"=>$this->identifier, "field"=>$field, "old"=>$old, "new"=>$value, "user"=>$user->getUsername(), "changeDate"=>date("Y-m-d H:i:s"));
            $DB->insert("parameter_candidate_history", $set);

            $DB->update("candidate", array($field=>$value), array("CandID"=>$this->identifier));
        }

        $this->tpl_data['success'] = true;

        // freeze it, just in case
        $this->form->freeze();
    }

    function candidate_parameters()
    {
        $config =& NDB_Config::singleton();
        $dateOptions = array(
            'language' => 'en',
            'format'   => 'YMd',
            'minYear'  => $config->getSetting('startYear') - 91,
            'maxYear'  => $config->getSetting('startYear') - 20,
            'addEmptyOption' => true,
            'emptyOptionValue' => null
            );

        $DB =& Database::singleton();

        $ethnicityList = array(null=>'');
        $success = Utility::getEthnicityList();
        if (PEAR::isError($success)) {
            return PEAR::raiseError("Utility::getEthnicityList error: ".$success->getMessage());
        }
        $ethnicityList = array_merge($ethnicityList,$success);
        unset($success);

        $candidate =& Candidate::singleton($this->identifier);
        if (PEAR::isError($candidate)) {
            return PEAR::raiseError("Candidate Error ($this->identifier): ".$candidate->getMessage());
        }

        // candID
        $this->tpl_data['candID'] = $candidate->getData('CandID');
        //Extract the fields from the parameter_type table
//        $DB->select("SELECT pt.ParameterTypeID, pt.Name, pt.Type, pt.SourceField, Description FROM parameter_type as pt, parameter_type_category as ptc, parameter_type_category_rel as ptcr WHERE pt.ParameterTypeID=ptcr.ParameterTypeID AND ptcr.ParameterTypeCategoryID=ptc.ParameterTypeCategoryID AND ptc.Name='Candidate Parameters' ORDER BY pt.name ASC", &$field_results);
        $field_results = $DB->pselect("SELECT SourceField, pt.Type FROM parameter_type pt JOIN parameter_type_category_rel ptcr on pt.ParameterTypeID = ptcr.ParameterTypeID JOIN parameter_type_category ptc on ptcr.ParameterTypeCategoryID=ptc.ParameterTypeCategoryID WHERE ptc.Name = 'Candidate Parameters' AND pt.Name != 'candidate_treatment' AND pt.Name != 'participant_status'");
        //If there are no defined fields pritn a message to that effect
        if(empty($field_results)){
            $this->form->addElement('static', "static", "No candidate parameters have been defined for this study");
            return;
        }

        //Loop through the fields and add them appropriately
        foreach($field_results AS $fresult) {
//            $val = $DB->pselectOne("SELECT ".$fresult['SourceField']." from candidate where CandID = $this->identifier");
            switch(substr($fresult['Type'],0,3)) {
                case "enu":
                    $options=substr($fresult['Type'],4);
                $options=trim($options,"()");
                $options=Utility::explodeEncapsulated(",", "'", $options);
                foreach ($options as $key=>$value) {
                    unset($options[$key]);
                    $key = $value;
                    $options[$key] = $value;
                }
//                $this->form->addElement('select', $fresult['SourceField'] . "_PTID_".$fresult['ParameterTypeID'], $fresult['Description'], $options);
                $this->form->addElement('select', $fresult['SourceField']."_CandID_".$this->identifier, $fresult['SourceField'], $options);
                break;

                case "dat":
//                    $this->form->addElement('date', $fresult['SourceField'] . "_PTID_".$fresult['ParameterTypeID'], $fresult['Description'], $dateOptions);
                    $this->form->addElement('date', $fresult['SourceField']."_CandID_".$this->identifier, $fresult['SourceField'], $dateOptions);
                break;

                case "int":
                    case "var":
                    case "tex":
                default:
                    //$this->form->addElement('text', $fresult['SourceField'] . "_PTID_".$fresult['ParameterTypeID'], $fresult['Description']);
                    $this->form->addElement('text', $fresult['SourceField']."_CandID_".$this->identifier, $fresult['SourceField']);

            }
            //$this->tpl_data['elements_list'][]= $fresult['SourceField']."_PTID_".$fresult['ParameterTypeID'];
            $this->tpl_data['elements_list'][]= $fresult['SourceField']."_CandID_".$this->identifier;
        }
    }
}
?>

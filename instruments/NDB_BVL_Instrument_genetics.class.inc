<?php
class NDB_BVL_Instrument_genetics extends NDB_BVL_Instrument
{
    /**
    * sets up basic data, such as the HTML_Quickform object, and so on.
    *
    * @param string $commentID  the CommentID identifying the data to load
    * @param string $page       if a multipage form, the page to show
    * @return void
    * @access public
    */
    function setup($commentID = NULL, $page = NULL){
        $this->formType="XIN";
        $this->form = new LorisForm('test_form');
        $this->page = $page;            // page label (number or
        // string - used by
        // user-defined child classes)
        
        // set the object properties
        $this->testName = "genetics";           // test_names.Test_name
        $this->table = 'genetics';              // name of database table corresponding to instrument
        // data keyed by commentID
        $this->commentID = $commentID;
        
        //The array of dates/timestamps to convert to database dates/timestamps
        //Any HTML_Quickform date elements must be listed here
        $this->dateTimeFields=array("Date_taken");
            
        //The array of selects with multiple answers allowed
        //Any HTML_Quickform multiple selects must be listed here
        $this->_selectMultipleElements = array();

        // required fields for data entry completion status
        $this->_requiredElements = array('Examiner', '<FIRST QUESTION OF EACH PAGE>');

        // setup the form
        $this->_setupForm();

    }
    
    //If the instrument is not paged, remove the switch from the _setupForm method and add all the form Elements in this function.
    
    /**
    * method to build the HTML_Quickform object into a paged form
    *
    * @return void
    * @access private
    */
    function _setupForm(){
        switch($this->page) {
            case "genetics_page1":
            $this->_page1();
            break;
            
            default:
            $this->_main();
            break;
        }
        //Defines the call back function for HTML Quickform to use when validating the form.
        $this->form->addFormRule(array(&$this,'XINValidate'));
    }
    
    /**
    * generates the main page of the form.
    *
    * @return void
    * @access private
    *
    */
    function _main(){
        // display test name
        $this->addHeader("Genetics");
        
        // automatically adds examiner & date of administration
        $this->_addMetadataFields();
    }
   
    function _page1(){
        
        $this->form->addElement("static", "gDNA_ng_ul", "gDNA_ng_ul");
        $this->form->addElement("static", "ApoE", "ApoE");
        $this->form->addElement("static", "apoE_allele_no", "apoE_allele_no");
        $this->form->addElement("static", "E4_allele_Bin", "E4_allele_Bin");
        $this->form->addElement("static", "Technicien_ApoE", "Technicien_ApoE");
        $this->form->addElement("static", "Method_ApoE", "Method_ApoE");
        $this->form->addElement("static", "Reference_ApoE", "Reference_ApoE");
        $this->form->addElement("static", "BchE_K_variant", "BchE_K_variant");
        $this->form->addElement("static", "K_variant_copie_no", "K_variant_copie_no");
        $this->form->addElement("static", "K_variant_bin", "K_variant_bin");
        $this->form->addElement("static", "Technicien_BchE", "Technicien_BchE");
        $this->form->addElement("static", "Method_BchE", "Method_BchE");
        $this->form->addElement("static", "Reference_BchE", "Reference_BchE");
        $this->form->addElement("static", "BDNF", "BDNF");
        $this->form->addElement("static", "BDNF_allele_no", "BDNF_allele_no");
        $this->form->addElement("static", "BDNF_copie_bin", "BDNF_copie_bin");
        $this->form->addElement("static", "Technicien_BDNF", "Technicien_BDNF");
        $this->form->addElement("static", "Method_BDNF", "Method_BDNF");
        $this->form->addElement("static", "Reference_BDNF", "Reference_BDNF");
        $this->form->addElement("static", "HMGR_Intron_M", "HMGR_Intron_M");
        $this->form->addElement("static", "Intron_M_allele_no", "Intron_M_allele_no");
        $this->form->addElement("static", "Intron_M_protective", "Intron_M_protective");
        $this->form->addElement("static", "Technicien_M", "Technicien_M");
        $this->form->addElement("static", "Method_M", "Method_M");
        $this->form->addElement("static", "Reference_M", "Reference_M");
        $this->form->addElement("static", "TLR4_rs_4986790", "TLR4_rs_4986790");
        $this->form->addElement("static", "TLR4_allele_no", "TLR4_allele_no");
        $this->form->addElement("static", "Technicien_TLR4", "Technicien_TLR4");
        $this->form->addElement("static", "Method_TLR4", "Method_TLR4");
        $this->form->addElement("static", "Reference_TLR4", "Reference_TLR4");
        $this->form->addElement("static", "PPP2r1A_rs_10406151", "PPP2r1A_rs_10406151");
        $this->form->addElement("static", "ppp2r1A_allele_no", "ppp2r1A_allele_no");
        $this->form->addElement("static", "ppp2r1A_copie_no", "ppp2r1A_copie_no");
        $this->form->addElement("static", "Technicien_ppp2r1a", "Technicien_ppp2r1a");
        $this->form->addElement("static", "Method_ppp2r1a", "Method_ppp2r1a");
        $this->form->addElement("static", "Reference_ppp2r1a", "Reference_ppp2r1a");
        $this->form->addElement("static", "CDK5RAP2_rs10984186", "CDK5RAP2_rs10984186");
        $this->form->addElement("static", "CDK5RAP2_rs10984186_allele_bin", "CDK5RAP2_rs10984186_allele_bin");
        $this->form->addElement("static", "CDK5RAP2_rs10984186_allele_no", "CDK5RAP2_rs10984186_allele_no");
        $this->form->addElement("static", "Method_CDK5RAP2", "Method_CDK5RAP2");
        $this->form->addElement("static", "Reference_CDK5RAP2", "Reference_CDK5RAP2");
        $this->form->addElement("static", "Technicien_CDK5RAP2", "Technicien_CDK5RAP2");
        $this->form->addElement("static", "comments", "comments");


        
    }
   
}
?>

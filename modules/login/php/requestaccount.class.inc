<?php
/**
 * Implements the LORIS request account page.
 *
 * PHP version 5
 *
 * @category   Behavioural
 * @package    Main
 * @subpackage Imaging
 * @author     Dave MacFarlane <david.macfarlane2@mcgill.ca>
 * @license    http://www.gnu.org/licenses/gpl-3.0.txt GPLv3
 * @link       https://www.github.com/aces/Loris/
 */
namespace LORIS\login;

/**
 * Implements the LORIS request account page.
 *
 * @category   Behavioural
 * @package    Main
 * @subpackage Imaging
 * @author     Dave MacFarlane <david.macfarlane2@mcgill.ca>
 * @license    http://www.gnu.org/licenses/gpl-3.0.txt GPLv3
 * @link       https://www.github.com/aces/Loris/
 */
class RequestAccount extends \NDB_Form
{
    /**
     * Determine whether the user has permission to view this page
     *
     * @return bool whether the user has access
     */
    function _hasAccess()
    {
        return true;
    }

    /**
     * Sets up the form elements on the page.
     *
     * @return void
     */
    function setup()
    {
        $config = \NDB_Config::singleton();
        $this->tpl_data['page_title'] = 'Request Account';

        $this->addBasicText(
            "firstname",
            "First name",
            array("placeholder" => "First Name")
        );
        $this->addBasicText(
            "lastname",
            "Last name",
            array("placeholder" => "Last Name")
        );
        $this->addBasicText(
            "institution",
            "Institution name",
            array("placeholder" => "Institution Name")
        );
        $this->addBasicText(
            "from",
            "Email address",
            array("placeholder" => "Institutional email address")
        );
        $this->addBasicText(
            "orcid",
            "ORCID",
            array("placeholder" => "(optional) ORCID iD ex. https://orcid.org/0000-0002-1694-233X")
        );

        // Get reCATPCHA keys
        $reCAPTCHAPrivate = $config->getSetting('reCAPTCHAPrivate');
        $reCAPTCHAPublic  = $config->getSetting('reCAPTCHAPublic');
        // Display reCAPTCHA if both private and public keys are set
        if ($reCAPTCHAPrivate && $reCAPTCHAPublic) {
            $tpl_data['captcha_key'] = $reCAPTCHAPublic;
        }

        $this->form->addFormRule(array(&$this, '_validate'));
    }

    /**
     * _validate validates the data that was submitted by the user
     *
     * @param array $values The values that were submitted to the page.
     *
     * @return a (possibly empty) array of errors
     */
    function _validate($values)
    {
        $errors = array();
        // FIXME: These error checks are direct ports from when the request
        // account page was a standalone php script (with the ridiculous
        // "name must be at least 3 characters" check removed, because some
        // people don't have three character long names..) The "required" checks
        // should probably be replaced with a required rule.
        if (empty($values['firstname'])) {
            $errors['firstname'] = "First name is required!";
        }
        if (empty($values['lastname'])) {
            $errors['lastname'] = "Last name is required!";
        }
        if (empty($values['institution'])) {
            $errors['institution'] = "Institution name is required!";
        }
        if (empty($values['from'])) {
            $errors['from'] = "Please provide a valid email!";
        } else if (!filter_var($_REQUEST['from'], FILTER_VALIDATE_EMAIL) ) {
            $errors['from'] = 'Please provide a valid email!';
        }
        if (!empty($values['orcid'])) {
            preg_match(
                '/https:[\/][\/]orcid[.]org[\/][0-9]{4}[\-][0-9]{4}[\-][0-9]{4}[\-][0-9-X]{4}/',
                $values['orcid'],
                $matches
            );
            if (empty($matches)) {
                $errors['orcid'] = 'Please provide a valid ORCID iD!';
            }
        }

        // I don't think this is required because insert uses prepared statements,
        // but I'm keeping it for now because it doesn't do any harm (unlike the
        // len > 3 check). Little Bobby Tables will just have to sign
        // up using a table alias. - Dave
        //
        // For each fields, check if quotes or if some HTML/PHP
        // tags have been entered
        foreach ($values as $field => $value) {
            if (preg_match('/["]/', html_entity_decode($value))) {
                $errors[$field] = "You can't use quotes in $field";
            }
            if (strlen($value) > strlen(strip_tags($value))) {
                $errors[$field] = "You can't use tags in $field";
            }
        }

        return $errors;
    }

    /**
     * _process inserts the new account with a pending flag after
     * the input has been validated.
     *
     * @param array $values The values that were submitted to the page.
     *
     * @return void
     */
    function _process($values)
    {
        $DB          = \Database::singleton();
        $name        = htmlspecialchars($_REQUEST["firstname"], ENT_QUOTES);
        $lastname    = htmlspecialchars($_REQUEST["lastname"], ENT_QUOTES);
        $institution = htmlspecialchars($_REQUEST["institution"], ENT_QUOTES);
        $from        = htmlspecialchars($_REQUEST["from"], ENT_QUOTES);
        $orcid       = htmlspecialchars($_REQUEST["orcid"] ?? '', ENT_QUOTES);
        $site        = array_search('Montreal', \Utility::getSiteList()); // the key for Montreal
        $fullname    = $name." ".$lastname;

        $vals = array(
                 'UserID'           => $from,
                 'Real_name'        => $fullname,
                 'First_name'       => $name,
                 'Last_name'        => $lastname,
                 'Institution'      => $institution,
                 'ORCID'            => $orcid,
                 'Pending_approval' => 'Y',
                 'Email'            => $from,
                 'account_request_date' => date('Y-m-d'),
                );

        // check email address' uniqueness
        $result = $DB->pselectOne(
            "SELECT COUNT(*) FROM users WHERE Email = :VEmail",
            array('VEmail' => $from)
        );

        $user_id = null;

        if ($result == 0) {
            // insert into DB only if email address doesn't exist
            $success = $DB->insert('users', $vals);
            // Get the ID of the new user and insert into user_psc_rel
            $user_id = $DB->getLastInsertId();

            $DB->insert(
                'user_psc_rel',
                array(
                 'UserID'   => $user_id,
                 'CenterID' => $site,
                )
            );

            // Notify Cecile & Jennifer
            \Email::send('cecile.madjar@mcin.ca,jennifer.tremblay-mercier@douglas.mcgill.ca',
                'notifier_custom.tpl',
                [
                    'notified_user'  => 'Cecile and Jennifer',
                    'custom_message' => "$fullname has requested an account for the Open PREVENT-AD.\n
                      Institution: $institution \n
                      Email: $from \n
                      ORCID: $orcid \n\n\n Sent from...",
                    'notifier_user'  => 'the Open PREVENT-AD System Helper'
                ]
            );
        }

        // Verify reCAPTCHA
        if (isset($values['g-recaptcha-response']) && isset($reCAPTCHAPrivate)) {
            $recaptcha = new \ReCaptcha\ReCaptcha($reCAPTCHAPrivate);
            $resp      = $recaptcha->verify(
                $values['g-recaptcha-response'],
                $_SERVER['REMOTE_ADDR']
            );
            if (!$resp->isSuccess()) {
                $errors         = $resp->getErrorCodes();
                $err['captcha'] = 'Please complete the reCaptcha!';
            }
        }
        // Show success message even if email already exists for security reasons
        $this->tpl_data['success'] = true;
    }
}

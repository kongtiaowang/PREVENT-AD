<?php
/**
 * Implements the user password reset page for LORIS.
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
namespace LORIS\contact;

/**
 * Implements the user password reset page for LORIS.
 *
 * @category   Behavioural
 * @package    Main
 * @subpackage Imaging
 * @author     Dave MacFarlane <david.macfarlane2@mcgill.ca>
 * @license    http://www.gnu.org/licenses/gpl-3.0.txt GPLv3
 * @link       https://www.github.com/aces/Loris/
 */
class Contact extends \NDB_Form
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
     * CommonPageSetup sets up the common form elements which
     * are on the page, regardless of HTTP request method.
     *
     * @return none
     */
    function setup()
    {
        $this->tpl_data['page_title'] = 'Contact';
        $this->addBasicText("name", "");
        $this->addBasicText("email", "");
        $this->addBasicTextArea(
            'request',
            'Request',
            array(
             'cols' => 140,
             'rows' => 5,
            )
        );
    }

    /**
     * _process updates the password of the user to a temporary password, if
     * username is a valid account. If not, it will still claim success for
     * security reasons.
     *
     * @param array $values The values that were submitted to the page.
     *
     * @return none
     */
    function _process($values)
    {

        $config = \NDB_Config::singleton();

        $postdata = http_build_query(
            array(
                'secret' => $config->getSetting('reCAPTCHAPrivate'),
                'response' => $values['g-recaptcha-response']
            )
        );

        $opts = array('http' =>
            array(
                'method'  => 'POST',
                'header'  => 'Content-Type: application/x-www-form-urlencoded',
                'content' => $postdata
            )
        );

        $context  = stream_context_create($opts);

        $result = file_get_contents('https://www.google.com/recaptcha/api/siteverify', false, $context);
        $result = json_decode($result, true);

        if ($result["success"] === false) {
            $this->tpl_data['success'] = ''
            . 'There was an error verifying your request. Please try again later.';
        } elseif ($result["success"] === true) {
            $this->tpl_data['success'] = ''
            . 'Thank you for your request.';

            // create the user object
            $name = $values['name'];
            $email = $values['email'];
            $request = $values['request'];
            $to = 'openpreventadsupport@mcin.ca';

            try {
                // check that the email is valid
                if (filter_var($email, FILTER_VALIDATE_EMAIL)) {
                      $config = \NDB_Config::singleton();
                      // send the email
                      $msg_data['study']    = $config->getSetting('title');
                      $msg_data['url']      = $config->getSetting('url');
                      $msg_data['name'] = $name;
                      $msg_data['email'] = $email;
                      $msg_data['request'] = $request;
                      \Email::send($to, 'contact.tpl', $msg_data);
                } else {
                    error_log(
                        $_SERVER['REMOTE_ADDR']
                        . '(' . $_SERVER['HTTP_X_FORWARDED_FOR'] . ')'
                        . " attempted request by $name from invalid $email with message $request"
                    );
                }
            } catch(\Exception $e) {
                error_log("Unhandled exception from Contact request: " . print_r($values, true) . " recaptcha results: " . print_r($result, true));
            }
        }
    }


}
?>

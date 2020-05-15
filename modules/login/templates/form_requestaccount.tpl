{if $captcha_key}
    <script src="https://www.google.com/recaptcha/api.js"></script>
{/if}
<script>
    let verification = {
      agreement_publication: false,
      agreement_commercialization: false,
      agreement_privacy: false,
      agreement_ethical_oversight: false,
      agreement_use_restriction: false,
      agreement_confidentiality: false,
      agreement_monitoring: false,
    };
    /*
     * Handles the agreement checkboxes
     *  and for enabling 'Request Account' button.
     */
    function handleAgreement(checkbox) {
        verification[checkbox.id] = checkbox.checked;
        let disable = false;
        for (let key in verification) {
          if (verification.hasOwnProperty(key)) {
            if (!verification[key]) {
              disable = true;
            }
          }
        }
        document.getElementById('request_account').disabled = disable;
    }
</script>
<div class="panel panel-default panel-center" style="max-width:650px;">
    <div class="panel-heading">
        <h3 class="panel-title">
            {$page_title}
        </h3>
    </div>
    <div class="panel-body">
        {if $success}
        <div class="success-message">
            <h1>Thank you!</h1>
            <p>Your request for an account has been received successfully.</p>
            <a href="/" class="btn btn-primary btn-block">
                Return to Login Page
            </a>
        </div>
        {else}
        <p class="text-center">
            Please fill in the form below to request a LORIS account.<br/>
            We will contact you once your account has been approved.
        </p>
        <form method="POST" name="form1" id="form1">
            <div class="form-group">
                {$form.firstname.html}
                {if $form.firstname.error}
                    <span id="helpBlock" class="help-block">
              <b class="text-danger">{$form.firstname.error}</b>
            </span>
                {/if}
            </div>
            <div class="form-group">
                {$form.lastname.html}
                {if $form.lastname.error}
                    <span id="helpBlock" class="help-block">
              <b class="text-danger">{$form.lastname.error}</b>
            </span>
                {/if}
            </div>
            <div class="form-group">
                {$form.institution.html}
                {if $form.institution.error}
                    <span id="helpBlock" class="help-block">
              <b class="text-danger">{$form.institution.error}</b>
            </span>
                {/if}
            </div>
            <div class="form-group">
                {$form.from.html}
                {if $form.from.error}
                    <span id="helpBlock" class="help-block">
              <b class="text-danger">{$form.from.error}</b>
            </span>
                {/if}
            </div>
            <div class="form-group">
                {$form.orcid.html}
                {if $form.orcid.error}
                    <span id="helpBlock" class="help-block">
              <b class="text-danger">{$form.orcid.error}</b>
            </span>
                {/if}
            </div>
            <div class="form-group">
                <table style='border:none;'>
                    <tr><b>Publication agreement:</b></tr>
                    <tr>
                        <td style='width:100%;'>
                            <ul>
                                <li>If I publish <i>abstracts</i> using data from PREVENT-AD, I agree to the following:
                                </li>
                            </ul>
                            <i>"I will cite PREVENT-AD as the source of data in the abstract if space allows"</i>
                            <ul>
                                <li>If I publish <i>manuscripts</i> using data from PREVENT-AD, I agree to the
                                    following:
                                </li>
                            </ul>
                            <i>"I will state the source of data and cite the primary publication of PREVENT-AD in the
                                methods section of my manuscripts by including language similar to the following: 'Data
                                used in preparation of this article were obtained from the Pre-symptomatic Evaluation of
                                Novel or Experimental Treatments for Alzheimer's Disease (PREVENT-AD) program. (Breitner
                                et al., 2016)'."</i>
                        </td>
                    </tr>
                    <tr>
                        <td style="padding-left:20px;">
                            <label for='agreement_publication'>
                                <input type='checkbox' id='agreement_publication' onclick='handleAgreement(this);'/>
                                <span style="color: #06335f">I agree.</span>
                            </label>
                        </td>
                    </tr>
                </table>
                <table style="padding-bottom: 60px;">
                    <tr><b>Commercialization agreement:</b></tr>
                    <tr>
                        <td style='width:100%;'>
                            <ul>
                                <li>I will not attempt to sell or claim intellectual property rights in the PREVENT-AD
                                    dataset
                                </li>
                            </ul>
                        </td>
                    </tr>
                    <tr>
                        <td style="padding-left:20px;">
                            <label for='agreement_commercialization'>
                                <input type='checkbox' id='agreement_commercialization' onclick='handleAgreement(this);'/>
                                <span style="color: #06335f">I agree.</span>
                            </label>
                        </td>
                    </tr>
                </table>
                <table>
                    <tr><b>Privacy agreement:</b></tr>
                    <tr>
                        <td style='width:100%;'>
                            <ul>
                                <li>I will not attempt to re-identify or re-contact individual participants,</li>
                                <li>In particular, I will not link the data to other datasets if that could lead to
                                    their re-identification
                                </li>
                            </ul>
                        </td>
                    </tr>
                    <tr>
                        <td style="padding-left:20px;">
                            <label for='agreement_privacy'>
                                <input type='checkbox' id='agreement_privacy' onclick='handleAgreement(this);'/>
                                <span style="color: #06335f">I agree.</span>
                            </label>
                        </td>
                    </tr>
                </table>
                <table>
                    <tr><b>Ethical Oversight agreement:</b></tr>
                    <tr>
                        <td style='width:100%;'>
                            <ul>
                                <li>I will obtain any required approvals for the use of the PREVENT-AD dataset</li>
                            </ul>
                        </td>
                    </tr>
                    <tr>
                        <td style="padding-left:20px;">
                            <label for='agreement_ethical_oversight'>
                                <input type='checkbox' id='agreement_ethical_oversight' onclick='handleAgreement(this);'/>
                                <span style="color: #06335f">I agree.</span>
                            </label>
                        </td>
                    </tr>
                </table>
                <table>
                    <tr><b>Use restriction agreement:</b></tr>
                    <tr>
                        <td style='width:100%;'>
                            <ul>
                                <li>This open PREVENT-AD dataset must be used for ‘neurosciences research’ as stipulated
                                    in the consent form.
                                </li>
                            </ul>
                        </td>
                    </tr>
                    <tr>
                        <td style="padding-left:20px;">
                            <label for='agreement_use_restriction'>
                                <input type='checkbox' id='agreement_use_restriction' onclick='handleAgreement(this);'/>
                                <span style="color: #06335f">I agree.</span>
                            </label>
                        </td>
                    </tr>
                </table>
                <table>
                    <tr><b>Confidentiality agreement:</b></tr>
                    <tr>
                        <td style='width:100%;'>
                            <ul>
                                <li>Sharing of this dataset must be done through this portal. Do not redistribute the
                                    data yourself. Redirect potential users to this portal so they can register and
                                    agree to these terms.
                                </li>
                            </ul>
                        </td>
                    </tr>
                    <tr>
                        <td style="padding-left:20px;">
                            <label for='agreement_confidentiality'>
                                <input type='checkbox' id='agreement_confidentiality' onclick='handleAgreement(this);'/>
                                <span style="color: #06335f">I agree.</span>
                            </label>
                        </td>
                    </tr>
                </table>
                <table>
                    <tr><b>Monitoring agreement:</b></tr>
                    <tr>
                        <td style='width:100%;'>
                            <ul>
                                <li>I will respond to requests from PREVENT-AD, if any. I will immediately report to
                                    PREVENT-AD activity that breaches these terms.
                                </li>
                            </ul>
                        </td>
                    </tr>
                    <tr>
                        <td style="padding-left:20px;">
                            <label for='agreement_monitoring'>
                                <input type='checkbox' id='agreement_monitoring' onclick='handleAgreement(this);'/>
                                <span style="color: #06335f">I agree.</span>
                            </label>
                        </td>
                    </tr>
                </table>
                <br>
            </div>
            <div class="form-group">
                {$form.radiologist.html}
            </div>
            {if $captcha_key}
                {* Google reCaptcha *}
                <div class="form-group">
                    <div class="g-recaptcha" data-sitekey="{$captcha_key}"></div>
                    <span id="helpBlock" class="help-block">
              <b class="text-danger">{$error_message['captcha']}</b>
            </span>
                </div>
            {/if}
            <div class="form-group">
                <input id="request_account" type="submit" name="Submit" class="btn btn-primary btn-block"
                       value="Request Account" disabled/>
            </div>
            <div class="form-group">
                <a href="/">Back to login page</a>
            </div>
            {/if}
    </div>
</div>

<style>
    table, th, td {
        padding: 7px;
    }

    th, td {
        padding: 7px;
    }

    ul {
        margin-bottom: 0;
    }

    .checkbox label {
        display: inline-block;
        padding-right: 10px;
        white-space: nowrap;
    }

    .checkbox input {
        vertical-align: middle;
    }

    .checkbox label span {
        vertical-align: middle;
    }
</style>

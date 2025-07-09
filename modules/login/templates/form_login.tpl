{include file="study_description.tpl"}
<div class="container">
    <div class="row">
        <section class="col-md-8">
            <div class="panel panel-default study-panel">
                <div class="panel-heading">
                </div>
                <div class="panel-body">
                    <section class="study-description">
                        {call name=addStudyDescription}
                    </section>
                </div>
            </div>
        </section>
        <section class="col-md-4">
            <div class="panel panel-default login-panel">
                <div class="panel-heading">
                    <h3 class="panel-title">Login to LORIS</h3>
                </div>
                <div class="panel-body">
                    {if $study_logo}
                        <section class="study-logo">
                            <img src="{$baseurl}/{$study_logo}" alt="{$study_title}"/>
                        </section>
                    {/if}
                    <form method="POST">
                        <div class="form-group">
                            <input type="text" name="username" class="form-control" placeholder="Username" value="{$username}"/>
                        </div>
                        <div class="form-group">
                            <input type="password" name="password" class="form-control" placeholder="Password" />
                            {if $error_message}
                                <span id="helpBlock" class="error-message text-danger">{$error_message}</span>
                            {/if}
                        </div>
                        <div class="form-group">
                            <input type="submit" name="login" class="btn btn-primary btn-block" value="Login" />
                        </div>
                    </form>
                    <div class="help-links">
                        <a href="/login/password-reset/">Forgot your password?</a><br/>
                        <a href="/login/request-account/">Request Account</a><br/>
                        <a href="/contact/">Contact</a>
                    </div>
                    <div class="help-text">
                        Chrome, or Chromium-based, browsers are recommended for optimal results.
                    </div>
                </div>
            </div>
        </section>
    </div>
</div>

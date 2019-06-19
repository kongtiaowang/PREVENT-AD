<div class="container">
  <div class="panel panel-default panel-center">
    <div class="panel-heading">
      <h3 class="panel-title">{$page_title}</h3>
    </div>
    <div class="panel-body">
      {if $success}
        <div class="success-message">
          <p>{$success}</p>
        </div>
      {else}
        <form method="POST">
          <p class="text-center">
            Name
          </p>
          <div class="form-group">
		{$form.name.html} 
                {if $form.name.error}
                <span id="helpBlock" class="help-block">
                   <b class="text-danger">{$form.name.error}</b>
                 </span>
                {/if}
          </div>
          <p class="text-center">
            Email
          </p>
          <div class="form-group">
                {$form.email.html}
                {if $form.email.error}
                <span id="helpBlock" class="help-block">
                   <b class="text-danger">{$form.email.error}</b>
                 </span>
                {/if}
          </div>
          <p class="text-center">
            Request
          </p>
          <div class="form-group">
                {$form.request.html}
                {if $form.request.error}
                <span id="helpBlock" class="help-block">
                   <b class="text-danger">{$form.request.error}</b>
                 </span>
                {/if}
          </div>
  {literal}
    <script src="https://www.google.com/recaptcha/api.js?render=6LeXh6kUAAAAALUkPdoxWz6RJ7aelB4SWCnAfaMh"></script>
    <script>
    grecaptcha.ready(function() {
        grecaptcha.execute('6LeXh6kUAAAAALUkPdoxWz6RJ7aelB4SWCnAfaMh', {action: 'homepage'}).then(function(token) {
            document.getElementById('g-recaptcha-response').value = token;
        });
    });
    </script>
  {/literal}
          <div class="form-group">
            <input type="hidden" id="g-recaptcha-response" name="g-recaptcha-response">
            <input type="submit" name="submit" class="btn btn-primary btn-block"
                   value="Submit"/>
          </div>
        </form>
      {/if}
    </div>
  </div>
</div>


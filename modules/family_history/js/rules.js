function firstdegreevalidate() {

    var valid = true;

    if ($("#family_member").val() === "") {
        $('label[for="family_member"]').html($('label[for="family_member"]').html() + " - required!").css('color', 'red');
        valid = false;
    } else if ($("#living_age").val() === "") {
        $('label[for="living_age"]').html($('label[for="living_age"]').html() + " - required!").css('color', 'red');
        valid = false;
    } else if ($("#death_age").val() === "") {
        $('label[for="death_age"]').html($('label[for="death_age"]').html() + " - required!").css('color', 'red');
        valid = false;
    } else if ($("#death_age").val() !== "" && $("#death_age").val().length <= 3 ) {
        if ($("#death_cause").val() === "" && $("#death_cause_status").val() === "") {
            $('label[for="death_cause"]').html($('label[for="death_cause"]').html() + " - required!").css('color', 'red');
            valid = false;
        }
    }

    if ($("#ad_dementia").val() === "") {
        $('label[for="ad_dementia"]').html($('label[for="ad_dementia"]').html() + " - required!").css('color', 'red');
        valid = false;
    } else if ($("#ad_dementia").val() !== "" && $("#ad_dementia_age").val() === "") {
        $('label[for="ad_dementia_age"]').html($('label[for="ad_dementia_age"]').html() + " - required!").css('color', 'red');
        valid = false;
    } else if ($("#ad_dementia").val() !== "" && $("#diagnosis_history").val() === "" && $("#diagnosis_history_status").val() === "") {
        $('label[for="diagnosis_history"]').html($('label[for="diagnosis_history"]').html() + " - required!").css('color', 'red');
        valid = false;
    }

    return valid;

}

function adothervalidate() {

return true;
}

function memoryproblemothersvalidate() {

return true;
}

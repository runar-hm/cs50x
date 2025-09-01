document.addEventListener('DOMContentLoaded',function(){
    console.log('halo');
    form = document.querySelector('form');
    form.addEventListener('submit', function(event){
        if (form.checkValidity()){
            event.preventDefault();
            document.querySelector('form').style.visibility = "hidden";
            document.querySelector('h2').innerHTML = "Tusen takk. Du hører fra meg."
            console.log('Halo');
        } else
        {
            console.log('invalid form');
        }
    })
});

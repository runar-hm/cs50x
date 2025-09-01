function wordSwitch(){
    const words = ["webpage","site","blog","cs50-assignment"];
    var n = words.length;
    for (var i = 0; i < n; i++){
        curr = document.querySelector('#roll-word').innerHTML;
        if (words[i] == curr){
            if (i == n -1){
                document.querySelector('#roll-word').innerHTML = words[0];
                break;
            }
            else{
                document.querySelector('#roll-word').innerHTML = words[i+1];
                break;
            }
        }
    }};



function interval(){window.setInterval(wordSwitch, 1000)};

document.addEventListener('DOMContentLoaded', interval());

document.addEventListener('DOMContentLoaded', function(event){
    document.querySelector('button').addEventListener('click', function(event){
        console.log("tes");
        text = document.getElementById('clickAnswer').innerHTML;
        if (text){
            document.getElementById('clickAnswer').innerHTML = "Stop clicking!"
        }else {
            document.getElementById('clickAnswer').innerHTML = "Why did you click?";
        }
    })
});

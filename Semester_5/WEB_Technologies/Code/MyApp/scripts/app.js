//MAIN FUNCTION
document.addEventListener("DOMContentLoaded" , () => {
    var btn = document.getElementById("change");
    var box = document.getElementById('box') ;
    var visible = true;

    var myfunction = function(){};

    btn.addEventListener ('click' , ()=>{

        // List Examples

        let marks = [34 , 23 , 23 , 12 , 67 , 10 , 89];
        console.log(marks.length);

        for(let i = 0 ; i < marks.length ; i++){
            const element = marks[i];
            console.log(element);
        }

        marks.sort(function(x , y){
            return y-x;
        });
        console.log("After sort",marks)

        let newMarks = marks.filter(function(m){
            return m <= 50;
        })

        console.log("After Filter",newMarks)



        
        let sum = 0;
        marks.forEach(function(element , index){
            sum = sum + element;
        });
        
        let res = sum/marks.length;

        let student = {
            "name" : "Ali",
            "age" : 22
        }

        for(let i = 0 ; i <= 10 ; i++){

        }

        var x = 10;
        while(x > 0){
            // logic
            x--;
        }
//  >    >=    <    <=     == ('10'==10)T   !=      &&    ||      ===('10'===10)F
        const name = ["One" , "Two" , "Three"]
        for (let i = 0 ; i < 3 ; i++){
            console.log("Element = "+ name[i]);
        }


        // Change any property of box
        if(visible){
            box.style.display = 'none';
            btn.innerText = "SHOW";
        }else{
            box.style.display = 'block';
            btn.innerText = "HIDE";
            box.style.backgroundColor = 'red';
        }
        visible = !visible;
        console.log(name);
    });
});
// Create list of marks (store random values from 1-100) 10 Size
// Create another list On Search button marks  > 80 will be store in new list. 
// Element.event('eventName' , function);
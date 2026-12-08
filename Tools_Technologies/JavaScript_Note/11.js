/* 
    Classes and Objects: 
    Classes in JavaScript are program-code templates or blueprints for creating objects. They encapsulate data with code to work on that data.
    Gives us a way to create many similar objects and deal with them using OOPs concepts.

    Objects are instances of classes and can have properties and methods. Or we can say A javaScript object is an entity having 
    state(variables) and behavior(functions). JS objects have a special property called prototype.
    Ex: 
    a object (direct way) => const studnet = { 
                                    fullName: "John Doe", 
                                    age: 20, 
                                    greet: function() { 
                                    console.log("Hello!");},
                                    getAge: () => { return this.age; }, // this access the age property of the object
                                    getName() { return this.fullName; } // this access the fullName property of the object
                                    };

    Prototype: is a property of every JavaScript object. It is automatically created when a new object is created. It 
    itself is an object. The prototype (general) property has different methods and properties automatically defined in 
    it and every time a new object is created, it inherits these properties and methods from the general prototype. It 
    is used to add properties and methods to an object.
    We can also create a prototype object and assign it to the prototype property of an object by using object.__proto__ = prototypeObject.
    By doing this, we can use the properties and methods of the 'prototype object' in the 'object'. This is called prototypal inheritance.
    Prorotype type -> reference to an object. If there is a method or property that present in both the object and its prototype, the method
    or property of the object will be used. 

    Ex:
    const employee = {
        calcSalary() {
            return this.salary * 12;
        }
    };

    const Tanvir = {
        name: "Tanvir",
        salary: 5000
    };

    Tanvir.__proto__ = employee;

    Lets return to Classes and Objects:

    object creation using class:
    class Student {
        constructor(name, age) {
            this.name = name;
            this.age = age;
        }

        greet() {
            console.log("Hello!");
        }

        getAge() {
            return this.age;
        }

        getName() {
            return this.name;
        }
        
        setRoll(roll) {
            this.roll = roll;
        }
    }

    We can create an object of the class using the 'new' keyword: let/const objectName = new ClassName();
    Ex:
    const student1 = new Student("John Doe", 20);
    student1.setRoll(101);

    Constructor: is a special method of a class that is called automatically when an object of the class is created. It is
    used to initialize the properties of the object. It is invoked using the 'new' keyword. It can also set values to the 
    properties of the object when initialized. 
    Ex:
        constructor(name, age) {
            this.name = name;
            this.age = age;
        }


    Inheritance: is a mechanism in which one class(child class) can inherit the properties and methods of another class(parent class). 
    The parent class is called the superclass or base class and the child class is called the subclass or derived class.
    Ex:
    class Parent {
        // parent class properties and methods
        constructor() {
            this.parentProperty = "I am a parent property";
        }
        hello() {
            console.log("Hello from parent class!");
        }

        bye() {
            console.log("Bye from parent class!");
        }
    }
    class Child extends Parent {
        constructor(age) {
        super(); // calls the constructor of the parent class and mandatory to call the super() method before using 'this' keyword in the constructor of the child class.
        this.age = age;

        // by default, the child class inherits the properties and methods of the parent class and can use them as object.parentMethod() or object.parentProperty.
        // can access the properties and methods of the parent class using 'super' keyword
        
        // Super keyword: is used to call the constructor of its parent class to access the parent's properties and methods.
        // syntax: super(arguments); // calls the constructor of the parent class with the specified arguments.
        //         super.parentMethod(arguments); // calls the parent class method with the specified arguments.
        // the sequence of constructor calls is: when a child class object is created, the constructor of the child class is called first, then the constructor of the 
        // parent class is called by the super() method. Then again go back to the child class constructor and then the child class constructor is executed.
        // If the parent constructor has a parameter, then the child class constructor must also have the same parameter and pass it to the super() method to get the 
        // value of the parent class property. Like, if parent class constructor: constructor(name) { this.name = name; } 
        // then child class constructor: constructor(name, age) { super(name); this.age = age; } Or else we can't access the parent class property in the child class.

        / child class properties and methods
        bye() {
            console.log("Bye from child class!");
        }
    }
    
    let childObj = new Child(18);
    childObj.hello(); // Hello from parent class!
    childObj.bye(); // Bye from child class! (overridden method)
    // If the child class has a method with the same name as the parent class, the child class method will be called. This is called method overriding.

*/

/*
Q1: You are creating a website for your college. Create a class User with 2 properties,name & email. It also has a method called viewData() that allows user to view website data.
Q2: Create a new class called Admin which inherits from User. Add a new method called editData to Admin that allows it to edit website data.
*/

let data = "Secret data for college website";
class User {
    constructor(name, email) {
        this.name = name;
        this.email = email;
    }

    viewData() {
        console.log(`Name: ${this.name}, Email: ${this.email}, Data: ${this.data}`);
    }
}

class Admin extends User {
    constructor(name, email) {
        super(name, email);
    }

    editData(newData) {
        this.data = newData;
        console.log(`Data edited by ${this.name}: ${this.data}`);
    }
}

let student1 = new User("John Doe", "john.doe@example.com");
let student2 = new User("Jane Smith", "jane.smith@example.com");
student1.viewData();

let teacher1 = new User("Mr. Smith", "mr.smith@example.com");
let teacher2 = new User("Ms. Johnson", "ms.johnson@example.com");
teacher1.viewData();

let admin1 = new Admin("Admin User", "admin.user@example.com");
admin1.editData("Updated secret data for college website");








/*
    Error Handling: 
    In js or any other programming language, errors are unexpected events that occur during the execution of a program. It can be caused by various reasons and can occur at 
    any time by anyone. It is not expected but it is normal to occur. It can be caused by various reasons like syntax errors, logical errors, runtime errors, etc.
    In JavaScript, when we face an error, it stops the execution of the program and throws an error message even if the further code is correct.
    So to handle the errors and continue the execution of the program, we use error handling technique called try-catch blocks.
    syntax: 
    try {
        // normal code or the code that may throw an error 
    } catch (error) { //error is an object that contains the error message and other properties
        // code to handle the error
    }

    There is also a try-catch-finally block which is used to execute the code in the finally block regardless of whether an error occurred or not. It is used to clean up 
    resources or perform any final actions. It is an optional block and can be used with try-catch block. It is executed after the try and catch blocks. It is used to 
    execute the code that must be executed
    syntax:
    try {
        // normal code or the code that may throw an error
    } catch (error) { //error is an object that contains the error message and other properties
        // code to handle the error
    } finally {
        // code to be executed regardless of whether an error occurred or not
    }
*/

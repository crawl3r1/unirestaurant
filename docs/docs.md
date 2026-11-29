Okay so lets separate DataManager from DataInitializer.

Okay so DataManager should actually initialize all the data, that means it needs to create all database schemas,
and DataInitializer in that case don't have a lot of purpose, actually.
That being said, we need to also make sure that all the manipulations with products should be done directly in Product
class, so we are moving all the functionality that is meant to be called externally to manipulate products to
Product.h and Product.cpp files. In that case, currently DataManager should be refactored and the setProduct 

Currently, we store all the data in cents. It means that we need to create Money class to convert cents to dollars in the future. 
Or whatever the value is.

So now that JSON is working, we need to think about architecture of the program itself, and how it should look.
Currently, we have several product types that are accessible via enum. The thing that I don't like, though, is that one DataManager class does all the job.


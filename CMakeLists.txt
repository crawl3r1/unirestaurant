cmake_minimum_required(VERSION 4.3)
project(unirestaurant)

set(CMAKE_CXX_STANDARD 23)

add_executable(unirestaurant main.cpp
        DataAccess/DataManager.cpp
        DataAccess/DataManager.h
        Product/Product.cpp
        Product/Product.h
        Money/Money.h
        Product/ProductRepository.cpp
        Product/ProductRepository.h
        DataAccess/DataSeeder.cpp
        DataAccess/DataSeeder.h
        Table/Table.cpp
        Table/Table.h
        DataAccess/Collection.h
        DataAccess/DataError.h
        Order/Order.cpp
        Order/Order.h
        Interface/PosApp.cpp
        Interface/PosApp.h
        DataAccess/IStorage.h
        DataAccess/JsonStorage.h
        DataAccess/JsonStorage.cpp
)

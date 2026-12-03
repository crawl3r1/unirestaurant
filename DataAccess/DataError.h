#pragma once
#include <string_view>

enum class DataError {
    InvalidId,
    DuplicateId,
    NotFound,
    InvalidType,
    EmptyName,
    InvalidPrice,
    InvalidSeats,
    MissingKey,
    WrongType,
    FileOpenFailed,
    FileWriteFailed,
    ParseFailed
};

constexpr std::string_view toString(DataError e) {
    switch (e) {
        case DataError::InvalidId: return "id is invalid";
        case DataError::DuplicateId: return "duplicate id";
        case DataError::NotFound: return "not found";
        case DataError::InvalidType: return "invalid type";
        case DataError::EmptyName: return "name is empty";
        case DataError::InvalidPrice: return "price is invalid";
        case DataError::InvalidSeats: return "invalid seats";
        case DataError::MissingKey: return "required key missing";
        case DataError::WrongType: return "value has the wrong type";
        case DataError::FileOpenFailed: return "cannot open file";
        case DataError::FileWriteFailed: return "write failed";
        case DataError::ParseFailed: return "invalid JSON";
    }
    return "unknown error";
}
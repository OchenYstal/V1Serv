#pragma once
#include <iostream>

enum class ResponseStatus
{
    Ok,
    Error,
    Data
};

struct Response
{
    ResponseStatus status;
    std::string message;

    public:
    std::string serialize() const;
};
#include "Response.hpp"

std::string Response::serialize() const 
{
    switch (status) 
    {
            case ResponseStatus::Ok: 
            return "OK " + message;
            case ResponseStatus::Error:
            return "ERR " + message;
            case ResponseStatus::Data:
            return "DATA " + message;
    }
}
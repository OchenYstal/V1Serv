#include "ClientService.hpp"
#include "BaseData.hpp"
#include "Protocol.hpp"
#include "Response.hpp"

Response CLService::HandleAddUser(const Command& cmd)
{
    DataBase db;

    auto uuid = cmd.args.at("uuid");
    if(cmd.args.find("uuid") == cmd.args.end())
    {
      resp.status = ResponseStatus::Error;
      resp.message = " user required";
      return resp;
    }
    if(cmd.args.find("limit") == cmd.args.end())
    {
      resp.status = ResponseStatus::Error;
      resp.message = "limit required";
      return resp;
    }
    int limit;
    try {
        limit = std::stoi(cmd.args.at("limit"));
    }
    catch(...) {
       resp.status = ResponseStatus::Error;
       resp.message = "limit is not a number";
        return resp;
    }
    if(limit <= 0)
    {
      resp.status = ResponseStatus::Error;
      resp.message = "Limit < 0";
      return resp;
    }
    if(db.userExists(uuid))
    {
      resp.status = ResponseStatus::Error;
      resp.message = "User alreade exists";
        return resp;
    }
    else if(db.addUser(uuid, limit))
    {
      resp.status = ResponseStatus::Ok;
      resp.message = "User Adding success";
      return resp;
    }
    resp.status = ResponseStatus::Error;
    resp.message = "Unknown";
    return resp;
}
Response CLService::HandleDelUser(const Command& cmd)
{
    DataBase db;
    auto uuid = cmd.args.at("uuid");
    int limit;
    try {
        limit = std::stoi(cmd.args.at("limit"));
    }
    catch(...) {
       resp.status = ResponseStatus::Error;
       resp.message = "limit is not a number";
        return resp;
    }
    if(cmd.args.find(uuid) == cmd.args.end())
    {
      db.delUser(uuid, limit);
      resp.status = ResponseStatus::Ok;
      resp.message = "user Delete success";
      return resp;
    }
    resp.status = ResponseStatus::Error;
    resp.message = "Unknown cmd";
    return resp;
}
int statCallback(void* data, int argc, char** argv, char**) {
    auto* acc = static_cast<StatAccumulator*>(data);
    acc->result += argv[0];
    acc->result += " ";
    acc->result += argv[1];
    acc->result += "\n";
    return 0;
}
Response CLService::HandleStatUser()
{
  DataBase db;
    StatAccumulator acc;

    if (!db.statUser(&acc, statCallback)) {
        return {ResponseStatus::Error, "DB error"};
    }

    if (acc.result.empty()) {
        return {ResponseStatus::Ok, "No users"};
    }

    return {ResponseStatus::Data, acc.result};
}
Response CLService::HandlePing()
{
  resp.status= ResponseStatus::Ok;
  resp.message = "Live";
  return resp;
}
Response CLService::handle(const Command& cmd)
{
    if(cmd.name == "ADD_USER")
    {
      return HandleAddUser(cmd);
    }
    if(cmd.type == CommandType::DelUser)
    {
      return HandleDelUser(cmd);
    }
    if(cmd.type == CommandType::StatUsers)
    {
      return HandleStatUser();
    }
    if(cmd.name == "PING")
    {
      return HandlePing();
    }
    return {resp.status = ResponseStatus::Error, resp.message = "Error handle"};
}
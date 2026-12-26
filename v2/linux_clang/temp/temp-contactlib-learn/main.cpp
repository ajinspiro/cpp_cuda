#include "CLI11.hpp"
#include <iostream>
#include <string>

void callback_db(const bool flagval_db_init, const bool flagval_db_destroy);
void callback_group_add_name(std::string groupname);
void callback_group_list();
void callback_group_delete(int groupid);

int main(int argc, char **argv, char **envp) {
  CLI::App app{"Library for your contacts."};
  app.require_subcommand(1);
  argv = app.ensure_utf8(argv);
  auto *db_cmd =
      app.add_subcommand("db", "Manage database.")->require_option(1);
  bool flagval_db_init = false, flagval_db_destroy = false;
  auto *flag_db_init =
      db_cmd->add_flag("--init", flagval_db_init, "Initialize the database.");
  auto *flag_db_destroy = db_cmd->add_flag("--destroy", flagval_db_destroy,
                                           "Destory the database.");
  flag_db_init->excludes(flag_db_destroy);
  db_cmd->callback([&flagval_db_init, &flagval_db_destroy]() {
    callback_db(flagval_db_init, flagval_db_destroy);
  });
  auto *group_cmd =
      app.add_subcommand("group", "Manage groups.")->require_subcommand(1);
  auto *group_cmd_add =
      group_cmd->add_subcommand("add", "Add a new contact group.");
  std::string groupname;
  group_cmd_add->add_option("name", groupname)->required();
  group_cmd_add->callback(
      [&groupname]() { callback_group_add_name(groupname); });
  auto *group_cmd_list = group_cmd->add_subcommand("list", "List all groups.");
  group_cmd_list->callback([]() { callback_group_list(); });
  // edit = todo
  auto *group_cmd_delete =
      group_cmd->add_subcommand("delete", "Delete a group by its id.");
  int groupid;
  group_cmd_delete->add_option("id", groupid, "Id of the group to delete.")
      ->required();
  group_cmd_delete->callback([&groupid]() { callback_group_delete(groupid); });
  CLI11_PARSE(app, argc, argv);
  return 0;
}
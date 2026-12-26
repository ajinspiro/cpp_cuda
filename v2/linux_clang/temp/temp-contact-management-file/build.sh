# sudo apt update && sudo apt install libsqlite3-dev sqlite3
# sqlite3 -header -box ./contactlib.sqlite3 "SELECT * FROM groups;"
clang-format -i main.cpp callback_db.cpp callback_group_add_name.cpp callback_group_delete.cpp callback_group_list.cpp dbhelpers.cpp
clang++ -std=c++20 -Iinclude -lsqlite3 main.cpp callback_db.cpp callback_group_add_name.cpp callback_group_delete.cpp callback_group_list.cpp dbhelpers.cpp -o contactlib
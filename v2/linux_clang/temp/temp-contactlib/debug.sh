clang++ \
--std=gnu++23 \
-Iinclude \
-lsqlite3 \
-g \
-O1 \
-fno-omit-frame-pointer \
-fsanitize=address \
ContactLibConnection.cpp \
main.cpp
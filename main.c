
#include <stdio.h>
#include <string.h>
#include <mysql/mysql.h>

int main(int argc, char *argv[])
{
    MYSQL *conn = mysql_init(NULL);
    MYSQL_STMT *stmt;

    if (!mysql_real_connect(conn, "localhost", "student",
                            "Student@123", "student_management",
                            0, NULL, 0))
    {
        printf("Connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }

    if (argc > 1 && strcmp(argv[1], "view") == 0)
    {
        if (mysql_query(conn, "SELECT * FROM students") != 0)
        {
            printf("Query failed: %s\n", mysql_error(conn));
            mysql_close(conn);
            return 1;
        }

        MYSQL_RES *result = mysql_store_result(conn);

        if (result == NULL)
        {
            printf("Result error: %s\n", mysql_error(conn));
            mysql_close(conn);
            return 1;
        }

        MYSQL_ROW row;

        while ((row = mysql_fetch_row(result)))
        {
            printf("%s,%s,%s,%s,%s\n",
                   row[0], row[1], row[2], row[3], row[4]);
        }

        mysql_free_result(result);
    }

    else if (argc > 1 && strcmp(argv[1], "add") == 0)
    {
        char name[100];
        int age;
        float attendance, marks;

        printf("Enter name: ");
        if (scanf(" %99[^\n]", name) != 1)
        {
            printf("Invalid name!\n");
            mysql_close(conn);
            return 1;
        }

        printf("Enter age: ");
        if (scanf("%d", &age) != 1)
        {
            printf("Invalid age!\n");
            mysql_close(conn);
            return 1;
        }

        printf("Enter attendance: ");
        if (scanf("%f", &attendance) != 1)
        {
            printf("Invalid attendance!\n");
            mysql_close(conn);
            return 1;
        }

        printf("Enter marks: ");
        if (scanf("%f", &marks) != 1)
        {
            printf("Invalid marks!\n");
            mysql_close(conn);
            return 1;
        }

        stmt = mysql_stmt_init(conn);

        if (stmt == NULL)
        {
            printf("Statement initialization failed!\n");
            mysql_close(conn);
            return 1;
        }

        const char *query =
            "INSERT INTO students (name, age, attendance, marks) VALUES (?, ?, ?, ?)";

        if (mysql_stmt_prepare(stmt, query, strlen(query)) != 0)
        {
            printf("Prepare failed: %s\n", mysql_stmt_error(stmt));
            mysql_stmt_close(stmt);
            mysql_close(conn);
            return 1;
        }

        MYSQL_BIND bind[4] = {0};
        unsigned long length = strlen(name);

        bind[0].buffer_type = MYSQL_TYPE_STRING;
        bind[0].buffer = name;
        bind[0].buffer_length = sizeof(name);
        bind[0].length = &length;

        bind[1].buffer_type = MYSQL_TYPE_LONG;
        bind[1].buffer = &age;

        bind[2].buffer_type = MYSQL_TYPE_FLOAT;
        bind[2].buffer = &attendance;

        bind[3].buffer_type = MYSQL_TYPE_FLOAT;
        bind[3].buffer = &marks;

        if (mysql_stmt_bind_param(stmt, bind) != 0)
        {
            printf("Bind failed: %s\n", mysql_stmt_error(stmt));
        }
        else if (mysql_stmt_execute(stmt) != 0)
        {
            printf("Insert failed: %s\n", mysql_stmt_error(stmt));
        }
        else
        {
            printf("Student added successfully!\n");
        }

        mysql_stmt_close(stmt);
    }

    else
    {
        printf("Usage: ./main view OR ./main add\n");
    }

    mysql_close(conn);

    return 0;
}

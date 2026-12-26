#ifndef INSTRUCTORMENU_H
#define INSTRUCTORMENU_H

class Department;
class Instructor;

class InstructorMenu {
public:
    void run(Department& dept, Instructor& instructor);
};

#endif
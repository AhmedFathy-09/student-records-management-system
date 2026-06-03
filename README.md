# Student Records Management System

A C++ application that acts as a basic university student database. I built this project at the end of my first semester using c++ to practice Object-Oriented Programming (OOP) fundamentals and understand how data objects connect with each other.

## Concepts Practiced
* **Classes & Objects:** Divided the code into separate classes ('Course, 'Person, and 'Student') to keep data well-organized.
* **Inheritance:** Derived the 'Student' class from the 'Person' class to practice reusing code for common attributes like name and email.
* **Friend Functions & Classes:** Used 'Friend' access so that the 'ManagementSystem' class and the 'updateCourseGp' function could safely interact with private course data.
* **Vectors & Loops:** Used a C++ standard vector to hold multiple student profiles and loops to search through them.

## What the Code Does
1. **Add Students:** Lets the user enter names, IDs, majors, and emails to register students.
2. **Track Courses:** Lets you input course codes, credits, and grades for individual students.
3. **Calculate GPA:** Automatically calculates and shows a student's GPA based on their courses.
4. **Search System:** Allows searching the database by a specific Student ID or looking up who is taking a specific course.

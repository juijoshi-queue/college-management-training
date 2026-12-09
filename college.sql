CREATE DATABASE IF NOT EXISTS college;
USE college;

CREATE TABLE IF NOT EXISTS employee (
    id INT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    dept_id INT,
    address VARCHAR(100),
    post VARCHAR(30),
    age INT,
    salary INT,
    phone VARCHAR(10)
);

CREATE TABLE IF NOT EXISTS course (
    id INT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    duration_months INT,
    fees INT,
    teacher_id INT,
    FOREIGN KEY (teacher_id) REFERENCES employee(id)
);

CREATE TABLE IF NOT EXISTS student (
    id INT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    age INT,
    contact VARCHAR(15),
    email VARCHAR(50),
    address VARCHAR(100),
    year INT,
    course_id INT,
    FOREIGN KEY (course_id) REFERENCES course(id)
);

CREATE USER IF NOT EXISTS'collegeuser'@'localhost'IDENTIFIED BY 'college123';
CREATE USER IF NOT EXISTS'collegeuser'@'127.0.0.1' IDENTIFIED BY 'college123';
GRANT ALL PRIVILEGES ON college.* TO 'collegeuser'@'localhost';
GRANT ALL PRIVILEGES ON college.* TO 'collegeuser'@'127.0.0.1';
FLUSH PRIVILEGES;

INSERT INTO employee (id, name, dept_id, address, post, age, salary, phone) VALUES
(101, 'Rajesh Sharma', 1, '12 MG Road, Mumbai', 'Professor', 45, 95000, '9876543210'),
(102, 'Sneha Patil', 1, '45 FC Road, Kharghar', 'Assistant Professor', 34, 65000, '9876543211'),
(103, 'Amit Verma', 2, '78 Koregaon Park, Bandra', 'Associate Professor', 39, 80000, '9876543212'),
(104, 'Priya Deshmukh', 3, '22 Kothrud, Airoli', 'Lab Instructor', 29, 45000, '9876543213'),
(105, 'Suresh Kulkarni', 4, '9 Baner Road, Thane', 'Admin Officer', 42, 55000, '9876543214');

INSERT INTO course (id, name, duration_months, fees, teacher_id) VALUES
(201, 'B.Tech Computer Science', 48, 120000, 101),
(202, 'B.Tech AI & ML', 48, 135000, 102),
(203, 'B.Sc Data Science', 36, 90000, 103),
(204, 'Diploma in Web Dev', 12, 40000, 104);

INSERT INTO student (id, name, age, contact, email, address, year, course_id) VALUES
(301, 'Kunal Metkari', 19, '9123456701', 'kunal.metkari@college.edu', '12 Shivajinagar, Pune', 2, 201),
(302, 'Dewesh Patil', 19, '9123456702', 'dewesh.patil@college.edu', '24 Kothrud, Pune', 2, 202),
(303, 'Rahul Patare', 18, '9123456703', 'rahul.patare@college.edu', '5 Camp, Pune', 1, 201),
(304, 'Aayush Wankhede', 20, '9123456704', 'aayush.w@college.edu', '88 Viman Nagar, Pune', 3, 203),
(305, 'Pratik More', 19, '9123456705', 'pratik.more@college.edu', '14 Wakad, Pune', 2, 202),
(306, 'Eshant More', 18, '9123456706', 'eshant.more@college.edu', '31 Hadapsar, Pune', 1, 204),
(307, 'Aditya Raut', 21, '9123456707', 'aditya.raut@college.edu', '19 Aundh, Pune', 4, 201),
(308, 'Neha Gupta', 19, '9123456708', 'neha.gupta@college.edu', '42 Baner, Pune', 2, 203),
(309, 'Siddharth Jain', 20, '9123456709', 'siddharth.j@college.edu', '7 Karve Nagar, Pune', 3, 202),
(310, 'Pooja Hegde', 18, '9123456710', 'pooja.hegde@college.edu', '63 Katraj, Pune', 1, 204);
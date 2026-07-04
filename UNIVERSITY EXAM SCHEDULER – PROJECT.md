### **UNIVERSITY EXAM SCHEDULER – PROJECT REPORT**

##### **1. Introduction**



The University Exam Scheduler is a C-language project designed to automate the scheduling of university exams while considering conflicts between subjects.

It allows inserting, updating, deleting exams, creating conflict relationships, and generating a valid exam timetable using a simple greedy graph-coloring algorithm.



The system provides a menu-driven interface and stores exam data dynamically. Conflicts between exams are represented as a graph, ensuring two conflicting exams are never scheduled on the same day.

##### 

##### 2\. Objectives



The main objectives of this project are:



To maintain and manage exam information efficiently.



To detect conflicts between exams.



To automatically generate a valid exam schedule using graph coloring.



To allow user-friendly operations like insert, update, delete, search, listing, etc.



To map exam days to real dates as specified by the user.



##### 3\. Project Features

###### 3.1 Exam Management



Add new exams



Update existing exams



Delete exams



Search exams by ID or CODE



Display all exams currently stored



###### 3.2 Conflict Management



Add conflicts between two exams (graph edge)



Remove exam along with its conflicts



Display the conflict graph



###### 3.3 Scheduling



Greedy graph-coloring algorithm



Automatically assigns each exam a “day”



User inputs a starting date, and the program generates real dates



Ensures conflicting exams never occur on same day



###### 3.4 Queue System



All insert/update/delete operations can be queued and processed together.



##### 4\. System Architecture



The project is organized into three main components:



###### 4.1 ExamStore (exam management module)



Stores all exam records dynamically using:



id



code



name



students



Functions:



Insert, update, delete exams



Search by ID or CODE



List exams

###### 

###### 4.2 Graph Module (conflict handling)



A conflict graph where:



Each exam = one vertex



Each conflict = one undirected edge



Uses adjacency lists to store graph representation.



Functions:



Add conflict (graph\_add\_edge)



Remove exam vertex



Print graph



###### 4.3 Scheduler Module



Implements a greedy graph coloring algorithm:



Steps:



Sort exams by degree (most conflicts first)



Assign the smallest available color not used by neighbors



Colors = exam days



Map days → real dates using time.h



##### 5\. Working Methodology

Step 1: User Adds Exams



The user provides:



Exam code



Exam name



Number of students



Step 2: User Adds Conflicts



These represent exams that cannot be scheduled on the same day.



Step 3: Generate Schedule



The scheduler:



Color codes each exam day



Displays exam timetable



Displays mapped calendar date



Step 4: Display Results



The user receives:



Number of days required



List of exams scheduled on each day



Real date associated with each exam day



##### 6\. Sample Output

Enter starting date (YYYY MM DD): 2025 12 10



Exam Schedule Generated: 2 day(s) required.



Day 1 (10-12-2025):

&nbsp; \[ID 0 | CS101 | DataStructures]



Day 2 (11-12-2025):

&nbsp; \[ID 1 | MA201 | Calculus]



##### 7\. Algorithms Used

###### 7.1 Graph Coloring (Greedy Algorithm)

For each exam in descending order of degree:

&nbsp;   For each adjacent (conflicting) exam:

&nbsp;       Mark used colors

&nbsp;   Assign the smallest unused color





Time Complexity: O(V²)

V = number of exams



##### 8\. Data Structures Used

Module	Structure	Purpose

ExamStore	Dynamic array	Store exam records

Graph	Adjacency list	Store conflicts

Queue	Circular queue	Batch processing of operations

Scheduler	Integer array	Store color (day) for each exam

##### 9\. Advantages



Prevents scheduling of conflicting exams



Automated timetable generation



Fast and efficient



User-friendly menu interface



Easily extendable



Supports real calendar dates



###### 10\. Limitations



Greedy graph coloring is not optimal in all cases



Does not consider exam duration or time slots



Does not avoid weekends unless explicitly added



Names must be single words (because scanf)



###### 11\. Future Enhancements



Skip weekends automatically



Provide multiple exam sessions per day



Add GUI (Graphical User Interface)



Allow multi-word exam names



Integrate student-wise conflict detection using data files



###### 12\. Conclusion



This project successfully demonstrates a working Exam Scheduling System using:



Dynamic memory management



Graph theory (conflict graph)



Greedy graph coloring algorithm



Queue-based request processing



User-friendly interface



It is an excellent practical combination of Data Structures and Algorithms in C applied to a real-world university scheduling problem.


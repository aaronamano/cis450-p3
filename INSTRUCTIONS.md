In this programming assignment, you will use semaphore together with pthread to implement a helpdesk problem.

# Instruction
A helpdesk consists of an awaiting room with 3 awaiting chairs, 1 assistants, and 1 service chair (a student will be served when he/she sits on this chair). If there are no students sitting on any awaiting chair, the assistant who is not busy should go to sleep. If a student enters the center and all chairs are occupied, then the student leaves the helpdesk. If all assistants are busy but chairs are available, then the student sits in one of the free chairs. If the assistant is asleep, the student wakes up the assistant to receive the service. We assume that all students are receiving the service in FCFS order. Use semaphores to coordinate the assistant and the students. Don’t implement any explicit queue since each semaphore has its own queue.

# Testing
In the main thread, you need to create one thread for each student and one thread for each assistant. The arrival time and service time for all students are showed as follows:

```
sid arrival_time service_time
  1            3           15
  2           11           10
  3           15            8
  4           20            5
  5           24            4
  6           29            6
  7           32            8
  8           35           14
  9           39            2
 10           47            9
```

Associated with every student is a unique id (sid) as the student ID, the arrival time (arrival_time) in seconds, and the service time (service_time) in seconds. Make sure that your simulation outputs information that clearly shows that your solution works. In particular, messages should be printed at the following times:

Whenever a student arrives at the helpdesk;

Whenever a student leaves the helpdesk without receiving any service;

Whenever a student starts to receive service;

Whenever a student is done with the service.

This is the right output:

```
Time  3: Student  1 arrives
Time  3: Student  1          starts
Time 11: Student  2 arrives
Time 15: Student  3 arrives
Time 18: Student  1                   done
Time 18: Student  2          starts
Time 20: Student  4 arrives
Time 24: Student  5 arrives
Time 28: Student  2                   done
Time 28: Student  3          starts
Time 29: Student  6 arrives
Time 32: Student  7 arrives
Time 32: Student  7                         leaves
Time 35: Student  8 arrives
Time 35: Student  8                         leaves
Time 36: Student  3                   done
Time 36: Student  4          starts
Time 39: Student  9 arrives
Time 41: Student  4                   done
Time 41: Student  5          starts
Time 45: Student  5                   done
Time 45: Student  6          starts
Time 47: Student 10 arrives
Time 51: Student  6                   done
Time 51: Student  9          starts
Time 53: Student  9                   done
Time 53: Student 10          starts
Time 62: Student 10                   done
```

# Coding and Hints
You are recommended to use threading programming in C/C++. The programming should be tested in the Ubuntu environment in your P1 and P2 as you ran all the simulations in homework assignments. Or you can test it on this online platform: https://www.onlinegdb.com/online_c_compiler

Use the sample code from https://gist.github.com/tausen/4261887 as the basic framework.

You could use usleep for the interarrival time between different threads and assistants’ sleep.1 You could use the Spin function 2 to simulate the service time.

Name your code as helpdesk.c and compile and run as follows:

Compilation: gcc -o helpdesk helpdesk.c -lpthread -lrt

Running: ./helpdesk

# Submission
Form a group on Canvas if you want to work with another student in the class. Specify the contribution made by each member if you work as a group.

Your submission includes two components: report and source codes. For your report, please follow the rubrics below:

Design and Testing Correctness

Threads

Assistant Coordination

Student Coordination

For Item 1, report your design and show the screenshots of the testing results. Each screenshot should include your usernames and the current time, which show that you did it by yourselves. For Items 2-4, please highlight the part of your code and provide some explanation, respectively. The report should be written in a “.docx", “.doc", or “.pdf" format.

Submit the report and the source code to the assignment folder P3 on Canvas. Any compression file format such as .zip is not permitted.

http://linux.die.net/man/3/usleepLinks

Download this: http://pages.cs.wisc.edu/~remzi/OSTEP/Code/code.intro.tgzLinks to an external site.. You can find the Spin function in common.h
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

// defining semaphores
sem_t lock_awaiting_room; // the lock for the awaiting room
sem_t lock_service_chair; // the lock for the service chair
sem_t students_ready;			// notifies the assistant that student(s) are in the awaiting room
sem_t assistant_ready;		// lets one student proceed once the assistant is ready
sem_t service_done;				// notifies the assistant that the current service is finished

int chairs = 0;				 // number of chairs in awaiting room
int service_chair = 0; // service chair status marked as 0 or 1
int elapsed_time = 0;	 // total time elapsed throughout the simulation

// create student struct
typedef struct _student_info
{
	int sid;					// unique student id
	int arrival_time; // arrival time
	int service_time; // service time
} student_info;

// create function prototypes
int enterAwaitingRoom(student_info *student);
void exitAwaitingRoom();
void enterServiceChair(student_info *student);
void exitServiceChair(student_info *student);
void receiveService(student_info *student);
void *studentThread(void *arg);
void *assistantThread(void *arg);

int main(void)
{
	// initialize semaphores
	sem_init(&lock_awaiting_room, 0, 1);
	sem_init(&lock_service_chair, 0, 1);
	sem_init(&students_ready, 0, 0);
	sem_init(&assistant_ready, 0, 0);
	sem_init(&service_done, 0, 0);

	// initialize student data
	student_info students[] = {
			/* sid, arrival_time, service_time */
			{1, 3, 15},
			{2, 11, 10},
			{3, 15, 8},
			{4, 20, 5},
			{5, 24, 4},
			{6, 29, 6},
			{7, 32, 8},
			{8, 35, 14},
			{9, 39, 2},
			{10, 47, 9}};

	// creating the threads
	pthread_t assistant_thread;
	pthread_t student_threads[10];

	pthread_create(&assistant_thread, NULL, assistantThread, NULL);

	for (int i = 0; i < 10; i++)
	{
		pthread_create(&student_threads[i], NULL, studentThread, &students[i]);
	}

	for (int i = 0; i < 10; i++)
	{
		pthread_join(student_threads[i], NULL);
	}

	return 0;
}

// THREAD FUNCTIONS
// assistant thread
void *assistantThread(void *arg)
{
	(void)arg;

	for (;;)
	{
		sem_wait(&students_ready);

		sem_post(&assistant_ready);

		sem_wait(&service_done);
	}
}

// student thread
void *studentThread(void *arg)
{
	student_info *student = arg;

	sleep(student->arrival_time);

	printf("Time %2d: Student %2d arrives\n", student->arrival_time, student->sid);

	if (!enterAwaitingRoom(student))
	{
		return NULL;
	}

	sem_wait(&assistant_ready);

	exitAwaitingRoom();
	enterServiceChair(student);
	receiveService(student);
	exitServiceChair(student);

	sem_post(&service_done);

	return NULL;
}

// AWAITING ROOM FUNCTIONS
int enterAwaitingRoom(student_info *student)
{
	sem_wait(&lock_awaiting_room);
	if (chairs == 3)
	{
		sem_post(&lock_awaiting_room);

		printf("Time %2d: Student %2d                         leaves\n", student->arrival_time, student->sid);
		return 0;
	}
	chairs++;
	sem_post(&students_ready);
	sem_post(&lock_awaiting_room);
	return 1;
}

void exitAwaitingRoom()
{
	sem_wait(&lock_awaiting_room);
	// decrement number of chairs by one
	chairs--;
	sem_post(&lock_awaiting_room);
}

// SERVICE CHAIR FUNCTIONS
// enter service chair
void enterServiceChair(student_info *student)
{
	sem_wait(&lock_service_chair);
	// the service chair is occupied so the value's switched to 1
	service_chair = 1;

	if (elapsed_time < student->arrival_time)
	{
		elapsed_time = student->arrival_time;
	}
	printf("Time %2d: Student %2d          starts\n", elapsed_time, student->sid);
}

// exit service chair
void exitServiceChair(student_info *student)
{
	// the service chair is vacant so the value's switched to 0
	service_chair = 0;
	printf("Time %2d: Student %2d                   done\n", elapsed_time, student->sid);
	sem_post(&lock_service_chair);
}

// receive service function
void receiveService(student_info *student)
{
	sleep(student->service_time);
	// add service_time to elapsed_time
	elapsed_time += student->service_time;
}

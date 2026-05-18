#ifndef FCFS_H
#define FCFS_H
#include "scheduler.h"
#pragma once
using namespace std;

// First-Come, First-Served scheduling.
class FCFS_Scheduler : public Scheduler{
private:
  queue<process> processQueue;
    bool isrunning=0;
public:
  FCFS_Scheduler();

  void addProcess(process p,int time) override;
  void beginOperation(int time) override;

};

#endif //FCFS_H

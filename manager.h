#ifndef MANAGER_H
#define MANAGER_H

#include "pool.h"

class Line;
class Package;

class Manager
{
	Line* mLine = nullptr;
	bool mIsOn = false;
	bool nextStep(Package* p);
	bool isHungry();
	Pool* firstFreePool(const Pool::Operation op, int from, bool isBackward = false);
public:
	Manager(Line* line);
	void on(bool is = true);
	void off(bool is = true);
	void update();
	bool addPackage(const QString& manifacture);
};

#endif // MANAGER_H

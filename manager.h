#ifndef MANAGER_H
#define MANAGER_H

class Line;
class Package;

class Manager
{
	Line* mLine = nullptr;
	bool mIsOn = false;
	bool nextStep(Package* p);
	bool isHungry();
public:
	Manager(Line* line);
	void on(bool is = true);
	void off(bool is = true);
	void update();
};

#endif // MANAGER_H

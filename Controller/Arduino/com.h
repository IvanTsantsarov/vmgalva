#ifndef COM_H
#define COM_H


class Com
{
	template<typename T>
	static T buff2value(char* b)
	{
		T v;
		((char*)&v)[0] = b[1];
		((char*)&v)[1] = b[2];
		((char*)&v)[2] = b[3];
		((char*)&v)[3] = b[4];
		return v;
	}


	template<typename T>
	static void value2buff(T v,char* b)
	{
		b[1] = ((char*)&v)[0];
		b[2] = ((char*)&v)[1];
		b[3] = ((char*)&v)[2];
		b[4] = ((char*)&v)[3];
	}


public:
	static float buff2float(char* b) { return buff2value<float>(b);	}
	static int buff2int(char* b) { return buff2value<int>(b); }
	static void float2buff(float v, char* b){ value2buff<float>(v, b); }
	static void int2buff(int v, char* b){ value2buff<int>(v, b); }
};

#endif // COM_H

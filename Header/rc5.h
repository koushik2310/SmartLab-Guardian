#define D1_ON    1
#define D1_OFF   2
#define D2_ON    3
#define D2_OFF   4

void RC5_Init(void);

unsigned char RC5_GetCommand(unsigned int *address,
                             unsigned int *command,
                             unsigned int *toggle);


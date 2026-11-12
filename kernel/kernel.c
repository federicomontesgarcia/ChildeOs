#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25
#define SCREEN_CELLS (SCREEN_WIDTH * SCREEN_HEIGHT)

static unsigned int cursor = 0;

void clear_screen(void);
void print(const char *text);

void kernel_main(void)
{
   clear_screen();

   print("ChildeOS funciona!\n");
   print("Consola VGA lista.");

   for (;;)
   {
   }

}

void clear_screen(void)
{
   volatile char *video = (volatile char *)0xB8000;
   unsigned int i;

   for (i = 0; i < SCREEN_CELLS; i++)
   {
       video[2 * i] = ' ';
       video[2 * i + 1] = 0x0F;
   }

   cursor = 0;
}

static void scroll_screen(void)
{
   volatile char *video = (volatile char *)0xB8000;
   unsigned int i;

   for (i = 0; i < (SCREEN_HEIGHT - 1) * SCREEN_WIDTH; i++)
   {
       video[2 * i] = video[2 * (i + SCREEN_WIDTH)];
       video[2 * i + 1] = video[2 * (i + SCREEN_WIDTH) + 1];
   }

   for (i = (SCREEN_HEIGHT - 1) * SCREEN_WIDTH; i < SCREEN_CELLS; i++)
   {
       video[2 * i] = ' ';
       video[2 * i + 1] = 0x0F;
   }

   cursor = (SCREEN_HEIGHT - 1) * SCREEN_WIDTH;
}

void print(const char *text)
{
   volatile char *video = (volatile char *)0xB8000;

   while (*text != '\0')
   {
       if (*text == '\n')
       {
           cursor += SCREEN_WIDTH - cursor % SCREEN_WIDTH;
       }
       else
       {
           video[2 * cursor] = *text;
           video[2 * cursor + 1] = 0x0F;
           cursor++;
       }

       if (cursor >= SCREEN_CELLS)
       {
           scroll_screen();
       }

       text++;
   }
}

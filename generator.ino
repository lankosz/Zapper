
const int output = 22;

bool set_frequency_txt(const char *s){
  Serial.print("set_frequency_txt char: ");
  Serial.print(s);
  int frequency = 0;
  int fraction = 0;
  while(*s && fraction < 4){
    if(isdigit(*s)) frequency = frequency * 10 + *s - '0';
    if(fraction > 0) fraction++;
    if(*s == '.' || *s == ',') fraction = 1;
    s++;
  }
  if(fraction == 0) fraction++;
  while(fraction < 4) {
    frequency *= 10;
    fraction++;
  }
  Serial.print("int: ");
  Serial.println(frequency);
  if(frequency < 1000000) {
    set_frequency(frequency);
    return true;
  }
  return false;
}

bool get_frequency_txt(char *s)
{
  int frequency = get_frequency();
  Serial.print("get_frequency_txt int: ");
  Serial.print(frequency);
  sprintf(s, "%d.%03d", frequency / 1000, frequency % 1000);
  while(s[strlen(s)-1] == '0') s[strlen(s)-1] = '\0';
  if(s[strlen(s)-1] == '.') s[strlen(s)-1] = '\0';
  Serial.print("get_frequency_txt char: ");
  Serial.print(s);
  return true;
}

void set_frequency(int freq)
{
  ledcChangeFrequency(output, freq, LEDC_TIMER_4_BIT);
//  ledcAttach(output, freq, LEDC_TIMER_4_BIT);   // resolution range is 1-14 bits (1-20 bits for ESP32)
  ledcWrite(output, 7);

  ledcChangeFrequency(17, freq, LEDC_TIMER_4_BIT); // led niebieska
  ledcWrite(17, 7);
}

int get_frequency(void)
{
  return ledcReadFreq(output);
}

void init_generator(void)
{
  ledcAttach(output, 100000, LEDC_TIMER_4_BIT);
  ledcAttach(17, 100000, LEDC_TIMER_4_BIT);
}
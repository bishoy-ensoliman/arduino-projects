int leftInput=A0;
int rightInput=A1;
int leftMotor=13;
int rightMotor=12;
int leftValue = 0;
int rightValue = 0;
void setup()
{
  pinMode (leftMotor, OUTPUT);
  pinMode (rightMotor, OUTPUT);
  analogReference(EXTERNAL);
}
void loop()
{
  leftValue = analogRead (leftInput);
  rightValue= analogRead (rightInput);

 if
   ( leftValue < 232 && rightValue < 310)
   {
     digitalWrite (leftMotor, HIGH);
     digitalWrite (rightMotor, HIGH);
   }
   else     
   {

     if
     ( leftValue > 232 && rightValue < 310)
    {
      digitalWrite (leftMotor, LOW);       
      digitalWrite (rightMotor, HIGH);
    }
 else {
   if (leftValue < 232 && rightValue > 310)
   {
   digitalWrite (rightMotor, LOW);
   digitalWrite (leftMotor, HIGH);
   }
   else
   {
     if (leftValue > 232 && rightValue > 310)
     {digitalWrite (rightMotor, LOW);
       digitalWrite (leftMotor, LOW);
     }}
      }
    }}

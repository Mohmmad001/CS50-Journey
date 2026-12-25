import re
import sys


def main():
    print(convert(input("Hours: ")))


def convert(s):

   match = re.search("^([0-9]?[0-9]):?([0-5][0-9])? (AM|PM) to ([0-9]?[0-9]):?([0-5][0-9])? (AM|PM)$" , s)


   if not match:
       raise ValueError


   first_time = int(match.group(1))
   if match.group(3) == "PM":
       if first_time != 12:
          first_time = 12 + first_time
   elif first_time == 12:
       first_time = 0


   end_time = int(match.group(4))

   if match.group(6) == "PM":
       if end_time != 12:
          end_time = 12 + end_time
   elif first_time == 12:
        first_time = 0


   first_time_min = (match.group(2))

   if first_time_min is None:
        first_time_min = 0
   else:
       first_time_min = int(first_time_min)

   second_time_min = match.group(5)

   if second_time_min is None:
       second_time_min = 0
   else:
       second_time_min = int(match.group(5))


   return f"{first_time:02}:{first_time_min:02} to {end_time:02}:{second_time_min:02}"



if __name__ == "__main__":
    main()

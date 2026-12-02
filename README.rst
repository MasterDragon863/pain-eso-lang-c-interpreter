====================================
PAIN EsoLang
====================================

**Pain** is an Esoteric Language, created by me. It is inspired by Brainf*ck. I created this project cause I was bored, and need something to do.
This is interpreter V2 rewritten in C89, the `original <https://github.com//masterdragon863/asm-eso-lang/>`_ was written in asm. Major things added here, is comments, and some better error messages. 

Every instruction in this language works like this::

        [operation][src][dest]

Thus, each instructions is 5 characters long. The src and destination are 2 hex digits.
The language relies on a 256 byte memory array. You can reference cells each cell in memory like you would an array, with an index, which are values 0 - 255 (in hex, so 00 to FF).
Commments are any characters that are not an instruction or 0 - 9, or A - F (only capitals). I prefer keeping all the comments in lower case to not accidently put a valid value in place.

The operations are shown as below:

.. list-table:: 
   :widths: 15 45 40
   :header-rows: 1

   * - Operation
     - What it Does
     - Example
   * - ``*``
     - The set operator, sets of dest to the value provided src
     - ``*F8F0`` sets the value of F0 to F8
   * - ``|``
     - The copy operator, copies the value in src to dest
     - ``|1F01`` copies the value in 1F to 01
   * - ``\``
     - Copy to reference operator Copies the value in src, to the cell addressed by dest
     - ``*00F1`` (set operator) ``F0F1`` copies the value in F0, to 00
   * - ``/``
     - Copy from reference operator Like the previous operator but the src value is referenced, instead of dest
     - ``*00F1`` (set operator) ``F1`` copies the value in 00, to F0
   * - ``+``
     - Addition operator, adds the value of src, into dest
     - `+0001`, adds the value of 00 into 01
   * - `-`
     - Subtraction operator, like the addition operator but with subtraction
     - `+0001`, subtracts the value of 00 from the value of 01
   * - ``[``
     - Jump back operator, if the value in src is not zero, jumps x instructions back, where x, is the value of dest
     - ``[0703,`` jumps back 3 instructions if 07 is not zero
   * - `]`
     - Jump front operator, like the jump back, operator, but jumps front instead
     - `]0609`, jumps ahead 9 instructions, if 06 is not zero
   * - `=`
     - Equality operator, sets dest to 1, if the values src and dest are equal, else 0
     - `=0CF3` sets F3 to 1, 0C == F3, else 0
   * - `<`
     - Output operator, outputs the value of src (as ascii) into stdout
     - `*5300<0000`, outputs 'S' into stdout
   * - `>`
     - Input operator, takes input from stdin (only 1 char) into dest, ignores `\n`
     - `>0001`, takes the input of stdin, into 01


If you do choose to write code in this, I wish you luck.

I compiled it with the following command::
  
      gcc main.c $(cat compile_flags.txt) -o pain


\*AI disclaimer
All of this code was human written

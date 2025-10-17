#include "reader.h"
#include "maltype.h"
#include "mem.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

Slice *
tokenize (char *s)
{
  int capacity = MINBUF;
  Slice *slices = ALLOC (capacity * sizeof (Slice));
  int i = 0;
  int curr = 0;
  while (s[i] != '\0')
    {
      if (curr >= capacity)
        RESIZE (slices, (capacity *= 2) * sizeof (Slice));

      switch (s[i])
        {
        case ' ':
        case '\t':
        case ',':
          i++;
          continue;
          break;

        case '~':
          slices[curr].start = i;
          if (s[i + 1] == '@')
            slices[curr].len = 2;
          else
            slices[curr].len = 1;
          i += slices[curr].len;
          break;

        case '@':
        case '[':
        case ']':
        case '{':
        case '}':
        case '(':
        case ')':
        case '\'':
        case '`':
        case '^':
          slices[curr].start = i;
          slices[curr].len = 1;
          i++;
          break;

        case ';':
          while (s[++i] != '\0')
            ;
          continue;
          break;

        case '"':
          slices[curr].start = i;
          while (s[++i] != '\0')
            {
              if (s[i] == '"' && s[i - 1] != '\\')
                {
                  i++;
                  break;
                }
            }
          slices[curr].len = i - slices[curr].start;
          break;

        default:
          slices[curr].start = i;
          for (i++; s[i] != '\0'; i++)
            {
              switch (s[i])
                {
                case ';':
                case ' ':
                case '\t':
                case ',':
                case '[':
                case ']':
                case '{':
                case '}':
                case '(':
                case ')':
                case '\'':
                case '`':
                case '"':
                  goto word_end;
                  break;
                default:
                  break;
                }
            }
        word_end:
          slices[curr].len = i - slices[curr].start;
          break;
        }

      curr++;
    }

  slices[i].start = -1;
  return slices;
}

MalType *
read_atom (Reader *reader)
{
  if (END_OF_READER (reader))
    return NULL;

  MalType *out;
  INIT (out);

  switch (CURR_TOKEN (reader)[0])
    {
    case '+':
    case '-':
      if (!(CURR_TOKEN_LEN (reader) >= 2 && isdigit (CURR_TOKEN (reader)[1])))
        goto symbol_label;
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
      out->type = m_number;
      sscanf (CURR_TOKEN (reader), "%lf", &out->num);
      break;

    symbol_label:
    default:
      out->type = m_symbol;
      out->sym = strndup (CURR_TOKEN (reader), CURR_TOKEN_LEN (reader));
      break;
    }

  STEP_READER (reader);
  return out;
}

MalType *
read_list (Reader *reader)
{
  // TODO: empty list shouldnt be flat NULL
  MalType *curr, *head;
  curr = head = NULL;

  STEP_READER (reader);
  while (CURR_TOKEN (reader)[0] != ')')
    {
      // TODO: cleanup before fail or return partial list from head?
      if (END_OF_READER (reader))
        return NULL;

      MalType *node = NEW (MalType);
      node->type = m_list;
      node->data = read_form (reader);
      node->next = NULL;

      if (head == NULL)
        head = node;
      else
        curr->next = node;

      curr = node;
    }
  STEP_READER (reader);

  return head;
}

MalType *
read_form (Reader *reader)
{
  if (CURR_TOKEN (reader)[0] == '(')
    return read_list (reader);
  else
    return read_atom (reader);
}

MalType *
read_str (char *s)
{
  Reader *reader;
  INIT (reader);
  reader->s = s;
  reader->slices = tokenize (s);
  reader->idx = 0;

  MalType *out = read_form (reader);

  FREE (reader->slices);
  FREE (reader);

  return out;
}

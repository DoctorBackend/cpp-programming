#ifndef STAMP_H
#define STAMP_H

enum MessageStatus {
  INVALID_HEADER=-1,
  WRONG_RECIPIENT=-2,
  INVALID_MESSAGE_DIGEST=-3,
  INVALID_HEADER_DIGEST=-4,
  VALID_EMAIL=1
};

void text_to_SHA1_digest(const char *text, char *digest);

int leading_zeros(const char digest[]);

bool file_to_SHA1_digest(const char* filename , char* digest);

bool make_header(const char* recipient ,const char* filename , char* header);

MessageStatus check_header(const char* email_addres , const char* header , const char* filename);

#endif

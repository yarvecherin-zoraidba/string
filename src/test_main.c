#include <check.h>
#include <stdlib.h>

Suite *my_suite(void);
Suite *test_my_sscanf(void);
Suite *test_my_printf(void);

int main() {
  SRunner *sr = srunner_create(NULL);

  srunner_add_suite(sr, my_suite());
  srunner_add_suite(sr, test_my_sscanf());
  srunner_add_suite(sr, test_my_printf());

  srunner_run_all(sr, CK_NORMAL);
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
//********************************************************************************************************************************
void fetchstatics() {
  for (uint8_t i = 0; i < sizeof(staticfiles.urls) / sizeof(staticfiles.urls[0]); i++) {
    // immer holen, FetchToFile entscheidet, ob wirklich geholt wird
    int32_t r = fetchToFile(staticfiles.urls[i], staticfiles.files[i], FFat);
  }
}
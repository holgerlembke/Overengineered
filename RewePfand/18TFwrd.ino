// Type Forwards
// solves the cross-definition of GIFDisplay and displayPage()

#define GxEPD2_DRIVER_CLASS GxEPD2_420c_GDEY0420F51  // GDEY0420F51 400x300, HX8717 (no inking)

typedef GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT> display_t;
display_t* display = NULL;

/* capture_create: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/capture_create.c had 18 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int capture_create(int a0, int a1, int a2)
{
  void *raster;
  void *frame;
  RwCamera *camera;
  RwV2d window;
  raster = RwRasterCreate(a0, a1, a2, 5);
  if (raster != 0)
  {
    frame = RwFrameCreate();
    if (frame != 0)
    {
      camera = RwCameraCreate();
      if (camera != 0)
      {
        camera->raster = raster;
        rw_object_set_frame(camera, frame);
        RwCameraSetNearClipPlane(camera, 0.1f);
        RwCameraSetFarClipPlane(camera, 250.0f);
        window.y = 0.4f;
        window.x = 0.4f;
        RwCameraSetViewWindow(camera, &window);
        capture_camera = camera;
 do { } while (0);
        capture_raster = raster;
        return 0;
      }
      RwFrameDestroy(frame);
    }
    RwRasterDestroy(raster);
  }
  return 1;
}

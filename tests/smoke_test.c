// SPDX-License-Identifier: GPL-2.0-or-later
//
// Port of the "smoke: device, queue, buffer, layer" test in
// rhi-zig/deps/metal/src/root.zig.

#include "metal-c/metal-c.h"
#include "test_harness.h"

#include <string.h>

// Exported by libobjc. The bindings hand back autoreleased objects (NSString,
// CAMetalLayer, ...) and a plain main() has no pool of its own to drain them
// into, so push one for the duration of the test.
extern void *objc_autoreleasePoolPush(void);
extern void objc_autoreleasePoolPop(void *context);

static void run(void) {
  // A device may be absent in a headless CI VM; the caller skips in that case.
  struct mtlc_device device = mtlc_create_system_default_device();

  // Reading a real property proves selector dispatch + NSString round-trips.
  const char *name = ns_string_utf8(mtlc_device_name(device));
  MTLC_CHECK(name != NULL);
  MTLC_CHECK(name != NULL && strlen(name) > 0);

  struct mtlc_command_queue queue = mtlc_device_new_command_queue(device);
  MTLC_CHECK(!mtlc_command_queue_is_nil(queue));

  struct mtlc_buffer buffer = mtlc_device_new_buffer(device, 256, 0);
  MTLC_CHECK(!mtlc_buffer_is_nil(buffer));
  MTLC_CHECK_EQ_UINT(mtlc_buffer_length(buffer), 256);

  // Class-method factory + struct-argument selector (proves the ABI path).
  struct ca_metal_layer layer = ca_metal_layer_new();
  ca_metal_layer_set_device(layer, device);
  ca_metal_layer_set_pixel_format(layer, MTLC_PIXEL_FORMAT_BGRA8UNORM);

  struct cg_size want = {64.0, 64.0};
  ca_metal_layer_set_drawable_size(layer, want);
  MTLC_CHECK_EQ_UINT(ca_metal_layer_pixel_format(layer),
                     MTLC_PIXEL_FORMAT_BGRA8UNORM);

  // Struct-return selector (CGSize) over objc_msgSend.
  struct cg_size got = ca_metal_layer_drawable_size(layer);
  MTLC_CHECK_EQ_DOUBLE(got.width, 64.0);
  MTLC_CHECK_EQ_DOUBLE(got.height, 64.0);

  // Owned by us (Cocoa `new*` rule); the layer is autoreleased, so it is not
  // released here.
  mtlc_buffer_release(buffer);
  mtlc_command_queue_release(queue);
  mtlc_device_release(device);
}

int main(void) {
  struct mtlc_device probe = mtlc_create_system_default_device();
  if (mtlc_device_is_nil(probe))
    MTLC_SKIP("no Metal device available");
  mtlc_device_release(probe);

  void *pool = objc_autoreleasePoolPush();
  run();
  objc_autoreleasePoolPop(pool);

  MTLC_TEST_REPORT();
}

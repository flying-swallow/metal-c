// SPDX-License-Identifier: GPL-2.0-or-later
//
// Port of rhi-zig/deps/metal/src/metal.zig. Selector strings are copied
// verbatim from the Zig source -- they are the contract with the framework.

#include "metal-c/metal.h"

#include "internal.h"

__MTLC_HANDLE_IMPL(mtlc_device);
__MTLC_HANDLE_IMPL(mtlc_command_queue);
__MTLC_HANDLE_IMPL(mtlc_command_buffer);
__MTLC_HANDLE_IMPL(mtlc_render_command_encoder);
__MTLC_HANDLE_IMPL(mtlc_buffer);
__MTLC_HANDLE_IMPL(mtlc_texture);
__MTLC_HANDLE_IMPL(mtlc_library);
__MTLC_HANDLE_IMPL(mtlc_function);
__MTLC_HANDLE_IMPL(mtlc_render_pipeline_state);
__MTLC_HANDLE_IMPL(mtlc_depth_stencil_state);
__MTLC_HANDLE_IMPL(mtlc_compile_options);
__MTLC_HANDLE_IMPL(mtlc_render_pipeline_descriptor);
__MTLC_HANDLE_IMPL(mtlc_vertex_descriptor);
__MTLC_HANDLE_IMPL(mtlc_vertex_attribute_descriptor_array);
__MTLC_HANDLE_IMPL(mtlc_vertex_attribute_descriptor);
__MTLC_HANDLE_IMPL(mtlc_vertex_buffer_layout_descriptor_array);
__MTLC_HANDLE_IMPL(mtlc_vertex_buffer_layout_descriptor);
__MTLC_HANDLE_IMPL(mtlc_render_pipeline_color_attachment_descriptor_array);
__MTLC_HANDLE_IMPL(mtlc_render_pipeline_color_attachment_descriptor);
__MTLC_HANDLE_IMPL(mtlc_render_pass_descriptor);
__MTLC_HANDLE_IMPL(mtlc_render_pass_color_attachment_descriptor_array);
__MTLC_HANDLE_IMPL(mtlc_render_pass_color_attachment_descriptor);
__MTLC_HANDLE_IMPL(mtlc_render_pass_depth_attachment_descriptor);
__MTLC_HANDLE_IMPL(mtlc_texture_descriptor);
__MTLC_HANDLE_IMPL(mtlc_depth_stencil_descriptor);

// A plain C function exported by the Metal framework, not an Objective-C
// method. Returns nil if Metal is unavailable.
extern id MTLCreateSystemDefaultDevice(void);

// -- Device -----------------------------------------------------------------

struct mtlc_device mtlc_create_system_default_device(void) {
  return mtlc_device_from_id((void *)MTLCreateSystemDefaultDevice());
}

struct ns_string mtlc_device_name(struct mtlc_device self) {
  return __MTLC_GET_OBJ(ns_string, self, "name");
}

bool mtlc_device_is_low_power(struct mtlc_device self) {
  __mtlc_bool r = __MTLC_MSG(__mtlc_bool)((id)self.obj,
                                          __MTLC_SEL("isLowPower"));
  return __MTLC_FROM_BOOL(r);
}

struct mtlc_command_queue
mtlc_device_new_command_queue(struct mtlc_device self) {
  return __MTLC_GET_OBJ(mtlc_command_queue, self, "newCommandQueue");
}

struct mtlc_buffer mtlc_device_new_buffer(struct mtlc_device self,
                                          mtlc_uinteger length,
                                          mtlc_uinteger options) {
  id r = __MTLC_MSG(id, mtlc_uinteger, mtlc_uinteger)(
      (id)self.obj, __MTLC_SEL("newBufferWithLength:options:"), length,
      options);
  return mtlc_buffer_from_id((void *)r);
}

struct mtlc_buffer mtlc_device_new_buffer_with_bytes(struct mtlc_device self,
                                                     const void *bytes,
                                                     mtlc_uinteger length,
                                                     mtlc_uinteger options) {
  id r = __MTLC_MSG(id, const void *, mtlc_uinteger, mtlc_uinteger)(
      (id)self.obj, __MTLC_SEL("newBufferWithBytes:length:options:"), bytes,
      length, options);
  return mtlc_buffer_from_id((void *)r);
}

struct mtlc_texture
mtlc_device_new_texture(struct mtlc_device self,
                        struct mtlc_texture_descriptor descriptor) {
  id r = __MTLC_MSG(id, id)((id)self.obj,
                            __MTLC_SEL("newTextureWithDescriptor:"),
                            (id)descriptor.obj);
  return mtlc_texture_from_id((void *)r);
}

struct mtlc_depth_stencil_state mtlc_device_new_depth_stencil_state(
    struct mtlc_device self, struct mtlc_depth_stencil_descriptor descriptor) {
  id r = __MTLC_MSG(id, id)(
      (id)self.obj, __MTLC_SEL("newDepthStencilStateWithDescriptor:"),
      (id)descriptor.obj);
  return mtlc_depth_stencil_state_from_id((void *)r);
}

struct mtlc_library mtlc_device_new_library_with_source(
    struct mtlc_device self, struct ns_string source,
    struct mtlc_compile_options options, struct ns_error *out_err) {
  id err = NULL;
  id r = __MTLC_MSG(id, id, id, id *)(
      (id)self.obj, __MTLC_SEL("newLibraryWithSource:options:error:"),
      (id)source.obj, (id)options.obj, &err);
  if (out_err != NULL)
    *out_err = ns_error_from_id((void *)err);
  return mtlc_library_from_id((void *)r);
}

struct mtlc_render_pipeline_state mtlc_device_new_render_pipeline_state(
    struct mtlc_device self, struct mtlc_render_pipeline_descriptor descriptor,
    struct ns_error *out_err) {
  id err = NULL;
  id r = __MTLC_MSG(id, id, id *)(
      (id)self.obj, __MTLC_SEL("newRenderPipelineStateWithDescriptor:error:"),
      (id)descriptor.obj, &err);
  if (out_err != NULL)
    *out_err = ns_error_from_id((void *)err);
  return mtlc_render_pipeline_state_from_id((void *)r);
}

// -- Command submission -----------------------------------------------------

struct mtlc_command_buffer
mtlc_command_queue_command_buffer(struct mtlc_command_queue self) {
  return __MTLC_GET_OBJ(mtlc_command_buffer, self, "commandBuffer");
}

void mtlc_command_queue_set_label(struct mtlc_command_queue self,
                                  struct ns_string label) {
  __MTLC_MSG(void, id)((id)self.obj, __MTLC_SEL("setLabel:"), (id)label.obj);
}

struct mtlc_render_command_encoder mtlc_command_buffer_render_command_encoder(
    struct mtlc_command_buffer self,
    struct mtlc_render_pass_descriptor descriptor) {
  id r = __MTLC_MSG(id, id)(
      (id)self.obj, __MTLC_SEL("renderCommandEncoderWithDescriptor:"),
      (id)descriptor.obj);
  return mtlc_render_command_encoder_from_id((void *)r);
}

void mtlc_command_buffer_present_drawable(struct mtlc_command_buffer self,
                                          void *drawable) {
  __MTLC_MSG(void, id)((id)self.obj, __MTLC_SEL("presentDrawable:"),
                       (id)drawable);
}

void mtlc_command_buffer_commit(struct mtlc_command_buffer self) {
  __MTLC_MSG(void)((id)self.obj, __MTLC_SEL("commit"));
}

void mtlc_command_buffer_wait_until_completed(struct mtlc_command_buffer self) {
  __MTLC_MSG(void)((id)self.obj, __MTLC_SEL("waitUntilCompleted"));
}

// -- Render command encoder -------------------------------------------------

void mtlc_render_command_encoder_set_render_pipeline_state(
    struct mtlc_render_command_encoder self,
    struct mtlc_render_pipeline_state state) {
  __MTLC_MSG(void, id)((id)self.obj, __MTLC_SEL("setRenderPipelineState:"),
                       (id)state.obj);
}

void mtlc_render_command_encoder_set_vertex_buffer(
    struct mtlc_render_command_encoder self, struct mtlc_buffer buffer,
    mtlc_uinteger offset, mtlc_uinteger index) {
  __MTLC_MSG(void, id, mtlc_uinteger, mtlc_uinteger)(
      (id)self.obj, __MTLC_SEL("setVertexBuffer:offset:atIndex:"),
      (id)buffer.obj, offset, index);
}

void mtlc_render_command_encoder_set_vertex_bytes(
    struct mtlc_render_command_encoder self, const void *bytes,
    mtlc_uinteger length, mtlc_uinteger index) {
  __MTLC_MSG(void, const void *, mtlc_uinteger, mtlc_uinteger)(
      (id)self.obj, __MTLC_SEL("setVertexBytes:length:atIndex:"), bytes, length,
      index);
}

void mtlc_render_command_encoder_set_viewport(
    struct mtlc_render_command_encoder self, struct mtlc_viewport viewport) {
  __MTLC_MSG(void, struct mtlc_viewport)((id)self.obj,
                                         __MTLC_SEL("setViewport:"), viewport);
}

void mtlc_render_command_encoder_set_depth_stencil_state(
    struct mtlc_render_command_encoder self,
    struct mtlc_depth_stencil_state state) {
  __MTLC_MSG(void, id)((id)self.obj, __MTLC_SEL("setDepthStencilState:"),
                       (id)state.obj);
}

void mtlc_render_command_encoder_set_scissor_rect(
    struct mtlc_render_command_encoder self, struct mtlc_scissor_rect rect) {
  __MTLC_MSG(void, struct mtlc_scissor_rect)(
      (id)self.obj, __MTLC_SEL("setScissorRect:"), rect);
}

void mtlc_render_command_encoder_draw_primitives(
    struct mtlc_render_command_encoder self,
    enum mtlc_primitive_type primitive_type, mtlc_uinteger vertex_start,
    mtlc_uinteger vertex_count) {
  __MTLC_MSG(void, mtlc_uinteger, mtlc_uinteger, mtlc_uinteger)(
      (id)self.obj, __MTLC_SEL("drawPrimitives:vertexStart:vertexCount:"),
      (mtlc_uinteger)primitive_type, vertex_start, vertex_count);
}

void mtlc_render_command_encoder_draw_indexed_primitives(
    struct mtlc_render_command_encoder self,
    enum mtlc_primitive_type primitive_type, mtlc_uinteger index_count,
    enum mtlc_index_type index_type, struct mtlc_buffer index_buffer,
    mtlc_uinteger index_buffer_offset) {
  __MTLC_MSG(void, mtlc_uinteger, mtlc_uinteger, mtlc_uinteger, id,
             mtlc_uinteger)(
      (id)self.obj,
      __MTLC_SEL("drawIndexedPrimitives:indexCount:indexType:indexBuffer:"
                 "indexBufferOffset:"),
      (mtlc_uinteger)primitive_type, index_count, (mtlc_uinteger)index_type,
      (id)index_buffer.obj, index_buffer_offset);
}

void mtlc_render_command_encoder_end_encoding(
    struct mtlc_render_command_encoder self) {
  __MTLC_MSG(void)((id)self.obj, __MTLC_SEL("endEncoding"));
}

// -- Resources --------------------------------------------------------------

void *mtlc_buffer_contents(struct mtlc_buffer self) {
  return __MTLC_MSG(void *)((id)self.obj, __MTLC_SEL("contents"));
}

mtlc_uinteger mtlc_buffer_length(struct mtlc_buffer self) {
  return __MTLC_MSG(mtlc_uinteger)((id)self.obj, __MTLC_SEL("length"));
}

mtlc_uinteger mtlc_texture_width(struct mtlc_texture self) {
  return __MTLC_MSG(mtlc_uinteger)((id)self.obj, __MTLC_SEL("width"));
}

mtlc_uinteger mtlc_texture_height(struct mtlc_texture self) {
  return __MTLC_MSG(mtlc_uinteger)((id)self.obj, __MTLC_SEL("height"));
}

// -- Shaders / pipeline state -----------------------------------------------

struct mtlc_function mtlc_library_new_function(struct mtlc_library self,
                                               struct ns_string function_name) {
  id r = __MTLC_MSG(id, id)((id)self.obj, __MTLC_SEL("newFunctionWithName:"),
                            (id)function_name.obj);
  return mtlc_function_from_id((void *)r);
}

// -- Descriptors ------------------------------------------------------------

struct mtlc_compile_options mtlc_compile_options_init(void) {
  return mtlc_compile_options_from_id(
      (void *)__mtlc_alloc_init("MTLCompileOptions"));
}

struct mtlc_render_pipeline_descriptor
mtlc_render_pipeline_descriptor_init(void) {
  return mtlc_render_pipeline_descriptor_from_id(
      (void *)__mtlc_alloc_init("MTLRenderPipelineDescriptor"));
}

void mtlc_render_pipeline_descriptor_set_vertex_function(
    struct mtlc_render_pipeline_descriptor self, struct mtlc_function function) {
  __MTLC_MSG(void, id)((id)self.obj, __MTLC_SEL("setVertexFunction:"),
                       (id)function.obj);
}

void mtlc_render_pipeline_descriptor_set_fragment_function(
    struct mtlc_render_pipeline_descriptor self, struct mtlc_function function) {
  __MTLC_MSG(void, id)((id)self.obj, __MTLC_SEL("setFragmentFunction:"),
                       (id)function.obj);
}

void mtlc_render_pipeline_descriptor_set_label(
    struct mtlc_render_pipeline_descriptor self, struct ns_string label) {
  __MTLC_MSG(void, id)((id)self.obj, __MTLC_SEL("setLabel:"), (id)label.obj);
}

void mtlc_render_pipeline_descriptor_set_vertex_descriptor(
    struct mtlc_render_pipeline_descriptor self,
    struct mtlc_vertex_descriptor vertex_descriptor) {
  __MTLC_MSG(void, id)((id)self.obj, __MTLC_SEL("setVertexDescriptor:"),
                       (id)vertex_descriptor.obj);
}

void mtlc_render_pipeline_descriptor_set_depth_attachment_pixel_format(
    struct mtlc_render_pipeline_descriptor self,
    enum mtlc_pixel_format format) {
  __MTLC_MSG(void, mtlc_uinteger)(
      (id)self.obj, __MTLC_SEL("setDepthAttachmentPixelFormat:"),
      (mtlc_uinteger)format);
}

struct mtlc_render_pipeline_color_attachment_descriptor_array
mtlc_render_pipeline_descriptor_color_attachments(
    struct mtlc_render_pipeline_descriptor self) {
  return __MTLC_GET_OBJ(mtlc_render_pipeline_color_attachment_descriptor_array,
                        self, "colorAttachments");
}

// -- MTLVertexDescriptor ----------------------------------------------------

struct mtlc_vertex_descriptor mtlc_vertex_descriptor_new(void) {
  return mtlc_vertex_descriptor_from_id(
      (void *)__mtlc_class_msg("MTLVertexDescriptor", "vertexDescriptor"));
}

struct mtlc_vertex_attribute_descriptor_array
mtlc_vertex_descriptor_attributes(struct mtlc_vertex_descriptor self) {
  return __MTLC_GET_OBJ(mtlc_vertex_attribute_descriptor_array, self,
                        "attributes");
}

struct mtlc_vertex_buffer_layout_descriptor_array
mtlc_vertex_descriptor_layouts(struct mtlc_vertex_descriptor self) {
  return __MTLC_GET_OBJ(mtlc_vertex_buffer_layout_descriptor_array, self,
                        "layouts");
}

struct mtlc_vertex_attribute_descriptor
mtlc_vertex_attribute_descriptor_array_object(
    struct mtlc_vertex_attribute_descriptor_array self, mtlc_uinteger index) {
  return __MTLC_GET_INDEXED(mtlc_vertex_attribute_descriptor, self, index);
}

void mtlc_vertex_attribute_descriptor_set_format(
    struct mtlc_vertex_attribute_descriptor self,
    enum mtlc_vertex_format format) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setFormat:"),
                                  (mtlc_uinteger)format);
}

void mtlc_vertex_attribute_descriptor_set_offset(
    struct mtlc_vertex_attribute_descriptor self, mtlc_uinteger offset) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setOffset:"),
                                  offset);
}

void mtlc_vertex_attribute_descriptor_set_buffer_index(
    struct mtlc_vertex_attribute_descriptor self, mtlc_uinteger index) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setBufferIndex:"),
                                  index);
}

struct mtlc_vertex_buffer_layout_descriptor
mtlc_vertex_buffer_layout_descriptor_array_object(
    struct mtlc_vertex_buffer_layout_descriptor_array self,
    mtlc_uinteger index) {
  return __MTLC_GET_INDEXED(mtlc_vertex_buffer_layout_descriptor, self, index);
}

void mtlc_vertex_buffer_layout_descriptor_set_stride(
    struct mtlc_vertex_buffer_layout_descriptor self, mtlc_uinteger stride) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setStride:"),
                                  stride);
}

void mtlc_vertex_buffer_layout_descriptor_set_step_function(
    struct mtlc_vertex_buffer_layout_descriptor self,
    enum mtlc_vertex_step_function step) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setStepFunction:"),
                                  (mtlc_uinteger)step);
}

void mtlc_vertex_buffer_layout_descriptor_set_step_rate(
    struct mtlc_vertex_buffer_layout_descriptor self, mtlc_uinteger rate) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setStepRate:"),
                                  rate);
}

// -- Render pipeline colour attachments -------------------------------------

struct mtlc_render_pipeline_color_attachment_descriptor
mtlc_render_pipeline_color_attachment_descriptor_array_object(
    struct mtlc_render_pipeline_color_attachment_descriptor_array self,
    mtlc_uinteger index) {
  return __MTLC_GET_INDEXED(mtlc_render_pipeline_color_attachment_descriptor,
                            self, index);
}

void mtlc_render_pipeline_color_attachment_descriptor_set_pixel_format(
    struct mtlc_render_pipeline_color_attachment_descriptor self,
    enum mtlc_pixel_format format) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setPixelFormat:"),
                                  (mtlc_uinteger)format);
}

// -- Render pass ------------------------------------------------------------

struct mtlc_render_pass_descriptor mtlc_render_pass_descriptor_new(void) {
  return mtlc_render_pass_descriptor_from_id((void *)__mtlc_class_msg(
      "MTLRenderPassDescriptor", "renderPassDescriptor"));
}

struct mtlc_render_pass_color_attachment_descriptor_array
mtlc_render_pass_descriptor_color_attachments(
    struct mtlc_render_pass_descriptor self) {
  return __MTLC_GET_OBJ(mtlc_render_pass_color_attachment_descriptor_array,
                        self, "colorAttachments");
}

struct mtlc_render_pass_depth_attachment_descriptor
mtlc_render_pass_descriptor_depth_attachment(
    struct mtlc_render_pass_descriptor self) {
  return __MTLC_GET_OBJ(mtlc_render_pass_depth_attachment_descriptor, self,
                        "depthAttachment");
}

struct mtlc_render_pass_color_attachment_descriptor
mtlc_render_pass_color_attachment_descriptor_array_object(
    struct mtlc_render_pass_color_attachment_descriptor_array self,
    mtlc_uinteger index) {
  return __MTLC_GET_INDEXED(mtlc_render_pass_color_attachment_descriptor, self,
                            index);
}

void mtlc_render_pass_color_attachment_descriptor_set_texture(
    struct mtlc_render_pass_color_attachment_descriptor self,
    struct mtlc_texture texture) {
  __MTLC_MSG(void, id)((id)self.obj, __MTLC_SEL("setTexture:"),
                       (id)texture.obj);
}

void mtlc_render_pass_color_attachment_descriptor_set_load_action(
    struct mtlc_render_pass_color_attachment_descriptor self,
    enum mtlc_load_action action) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setLoadAction:"),
                                  (mtlc_uinteger)action);
}

void mtlc_render_pass_color_attachment_descriptor_set_store_action(
    struct mtlc_render_pass_color_attachment_descriptor self,
    enum mtlc_store_action action) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setStoreAction:"),
                                  (mtlc_uinteger)action);
}

void mtlc_render_pass_color_attachment_descriptor_set_clear_color(
    struct mtlc_render_pass_color_attachment_descriptor self,
    struct mtlc_clear_color color) {
  __MTLC_MSG(void, struct mtlc_clear_color)(
      (id)self.obj, __MTLC_SEL("setClearColor:"), color);
}

void mtlc_render_pass_depth_attachment_descriptor_set_texture(
    struct mtlc_render_pass_depth_attachment_descriptor self,
    struct mtlc_texture texture) {
  __MTLC_MSG(void, id)((id)self.obj, __MTLC_SEL("setTexture:"),
                       (id)texture.obj);
}

void mtlc_render_pass_depth_attachment_descriptor_set_load_action(
    struct mtlc_render_pass_depth_attachment_descriptor self,
    enum mtlc_load_action action) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setLoadAction:"),
                                  (mtlc_uinteger)action);
}

void mtlc_render_pass_depth_attachment_descriptor_set_store_action(
    struct mtlc_render_pass_depth_attachment_descriptor self,
    enum mtlc_store_action action) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setStoreAction:"),
                                  (mtlc_uinteger)action);
}

void mtlc_render_pass_depth_attachment_descriptor_set_clear_depth(
    struct mtlc_render_pass_depth_attachment_descriptor self, double depth) {
  __MTLC_MSG(void, double)((id)self.obj, __MTLC_SEL("setClearDepth:"), depth);
}

// -- MTLTextureDescriptor ---------------------------------------------------

struct mtlc_texture_descriptor mtlc_texture_descriptor_init(void) {
  return mtlc_texture_descriptor_from_id(
      (void *)__mtlc_alloc_init("MTLTextureDescriptor"));
}

struct mtlc_texture_descriptor
mtlc_texture_descriptor_texture_2d(enum mtlc_pixel_format format,
                                   mtlc_uinteger width, mtlc_uinteger height,
                                   bool mipmapped) {
  id cls = (id)__mtlc_class("MTLTextureDescriptor");
  id r = __MTLC_MSG(id, mtlc_uinteger, mtlc_uinteger, mtlc_uinteger,
                    __mtlc_bool)(
      cls,
      __MTLC_SEL("texture2DDescriptorWithPixelFormat:width:height:mipmapped:"),
      (mtlc_uinteger)format, width, height, __MTLC_TO_BOOL(mipmapped));
  return mtlc_texture_descriptor_from_id((void *)r);
}

void mtlc_texture_descriptor_set_pixel_format(
    struct mtlc_texture_descriptor self, enum mtlc_pixel_format format) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setPixelFormat:"),
                                  (mtlc_uinteger)format);
}

void mtlc_texture_descriptor_set_width(struct mtlc_texture_descriptor self,
                                       mtlc_uinteger width) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setWidth:"), width);
}

void mtlc_texture_descriptor_set_height(struct mtlc_texture_descriptor self,
                                        mtlc_uinteger height) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setHeight:"),
                                  height);
}

void mtlc_texture_descriptor_set_texture_type(
    struct mtlc_texture_descriptor self, enum mtlc_texture_type texture_type) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setTextureType:"),
                                  (mtlc_uinteger)texture_type);
}

void mtlc_texture_descriptor_set_usage(struct mtlc_texture_descriptor self,
                                       mtlc_uinteger usage) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setUsage:"), usage);
}

void mtlc_texture_descriptor_set_storage_mode(
    struct mtlc_texture_descriptor self, enum mtlc_storage_mode mode) {
  __MTLC_MSG(void, mtlc_uinteger)((id)self.obj, __MTLC_SEL("setStorageMode:"),
                                  (mtlc_uinteger)mode);
}

// -- MTLDepthStencilDescriptor ----------------------------------------------

struct mtlc_depth_stencil_descriptor mtlc_depth_stencil_descriptor_init(void) {
  return mtlc_depth_stencil_descriptor_from_id(
      (void *)__mtlc_alloc_init("MTLDepthStencilDescriptor"));
}

void mtlc_depth_stencil_descriptor_set_depth_compare_function(
    struct mtlc_depth_stencil_descriptor self,
    enum mtlc_compare_function func) {
  __MTLC_MSG(void, mtlc_uinteger)(
      (id)self.obj, __MTLC_SEL("setDepthCompareFunction:"),
      (mtlc_uinteger)func);
}

void mtlc_depth_stencil_descriptor_set_depth_write_enabled(
    struct mtlc_depth_stencil_descriptor self, bool enabled) {
  __MTLC_MSG(void, __mtlc_bool)((id)self.obj,
                                __MTLC_SEL("setDepthWriteEnabled:"),
                                __MTLC_TO_BOOL(enabled));
}

// SPDX-License-Identifier: GPL-2.0-or-later
//
// Metal (MTL) bindings -- the curated subset the RHI backend needs. Each type is
// a typed view over an objc_object*; every function forwards to objc_msgSend
// with the selector named in the matching metal-cpp header. Extend on demand.
//
// Port of rhi-zig/deps/metal/src/metal.zig.
//
// Ownership follows Cocoa (see MTLC_HANDLE in types.h): anything from a
// *_new_* function or a descriptor _init is caller-owned -- release it. Getters
// return autoreleased objects you do not own.

#ifndef MTLC_METAL_H
#define MTLC_METAL_H

#include "metal-c/foundation.h"
#include "metal-c/types.h"

// -- Handles ----------------------------------------------------------------
//
// Declared up front because they are passed and returned by value, so every
// signature below needs the complete type.

MTLC_HANDLE(mtlc_device);
MTLC_HANDLE(mtlc_command_queue);
MTLC_HANDLE(mtlc_command_buffer);
MTLC_HANDLE(mtlc_render_command_encoder);
MTLC_HANDLE(mtlc_buffer);
MTLC_HANDLE(mtlc_texture);
MTLC_HANDLE(mtlc_library);
MTLC_HANDLE(mtlc_function);
MTLC_HANDLE(mtlc_render_pipeline_state);
MTLC_HANDLE(mtlc_depth_stencil_state);
MTLC_HANDLE(mtlc_compile_options);
MTLC_HANDLE(mtlc_render_pipeline_descriptor);
MTLC_HANDLE(mtlc_vertex_descriptor);
MTLC_HANDLE(mtlc_vertex_attribute_descriptor_array);
MTLC_HANDLE(mtlc_vertex_attribute_descriptor);
MTLC_HANDLE(mtlc_vertex_buffer_layout_descriptor_array);
MTLC_HANDLE(mtlc_vertex_buffer_layout_descriptor);
MTLC_HANDLE(mtlc_render_pipeline_color_attachment_descriptor_array);
MTLC_HANDLE(mtlc_render_pipeline_color_attachment_descriptor);
MTLC_HANDLE(mtlc_render_pass_descriptor);
MTLC_HANDLE(mtlc_render_pass_color_attachment_descriptor_array);
MTLC_HANDLE(mtlc_render_pass_color_attachment_descriptor);
MTLC_HANDLE(mtlc_render_pass_depth_attachment_descriptor);
MTLC_HANDLE(mtlc_texture_descriptor);
MTLC_HANDLE(mtlc_depth_stencil_descriptor);

// -- Device -----------------------------------------------------------------

// MTLCreateSystemDefaultDevice() -- the system default GPU, or nil if Metal is
// unavailable (check with mtlc_device_is_nil). Owned by the caller.
MTLC_EXTERN_C struct mtlc_device mtlc_create_system_default_device(void);

// -[MTLDevice name] (autoreleased NSString). Never nil.
MTLC_EXTERN_C struct ns_string mtlc_device_name(struct mtlc_device self);

// -[MTLDevice isLowPower] -- true for integrated GPUs.
MTLC_EXTERN_C bool mtlc_device_is_low_power(struct mtlc_device self);

// -[MTLDevice newCommandQueue]. Owned by the caller.
MTLC_EXTERN_C struct mtlc_command_queue
mtlc_device_new_command_queue(struct mtlc_device self);

// -[MTLDevice newBufferWithLength:options:]. Owned by the caller.
// `options` is an OR of MTLC_RESOURCE_* constants; 0 is Metal's default.
MTLC_EXTERN_C struct mtlc_buffer
mtlc_device_new_buffer(struct mtlc_device self, mtlc_uinteger length,
                       mtlc_uinteger options);

// -[MTLDevice newBufferWithBytes:length:options:] -- initialise from CPU
// memory. Owned by the caller.
MTLC_EXTERN_C struct mtlc_buffer
mtlc_device_new_buffer_with_bytes(struct mtlc_device self, const void *bytes,
                                  mtlc_uinteger length, mtlc_uinteger options);

// -[MTLDevice newTextureWithDescriptor:]. Owned by the caller.
MTLC_EXTERN_C struct mtlc_texture
mtlc_device_new_texture(struct mtlc_device self,
                        struct mtlc_texture_descriptor descriptor);

// -[MTLDevice newDepthStencilStateWithDescriptor:]. Owned by the caller.
MTLC_EXTERN_C struct mtlc_depth_stencil_state
mtlc_device_new_depth_stencil_state(
    struct mtlc_device self, struct mtlc_depth_stencil_descriptor descriptor);

// -[MTLDevice newLibraryWithSource:options:error:]. Owned by the caller.
//
// `options` may be nil (pass mtlc_compile_options_from_id(NULL)). On failure
// the result is nil and, when `out_err` is non-NULL, *out_err holds the
// autoreleased NSError -- do not release it. *out_err is always written when
// out_err is non-NULL, so it is nil on success.
MTLC_EXTERN_C struct mtlc_library mtlc_device_new_library_with_source(
    struct mtlc_device self, struct ns_string source,
    struct mtlc_compile_options options, struct ns_error *out_err);

// -[MTLDevice newRenderPipelineStateWithDescriptor:error:]. Owned by the
// caller. `out_err` behaves as in mtlc_device_new_library_with_source.
MTLC_EXTERN_C struct mtlc_render_pipeline_state
mtlc_device_new_render_pipeline_state(
    struct mtlc_device self, struct mtlc_render_pipeline_descriptor descriptor,
    struct ns_error *out_err);

// -- Command submission -----------------------------------------------------

// -[MTLCommandQueue commandBuffer] (autoreleased).
MTLC_EXTERN_C struct mtlc_command_buffer
mtlc_command_queue_command_buffer(struct mtlc_command_queue self);

// -[MTLCommandQueue setLabel:].
MTLC_EXTERN_C void mtlc_command_queue_set_label(struct mtlc_command_queue self,
                                                struct ns_string label);

// -[MTLCommandBuffer renderCommandEncoderWithDescriptor:] (autoreleased).
MTLC_EXTERN_C struct mtlc_render_command_encoder
mtlc_command_buffer_render_command_encoder(
    struct mtlc_command_buffer self,
    struct mtlc_render_pass_descriptor descriptor);

// -[MTLCommandBuffer presentDrawable:] -- schedules the drawable for
// presentation. `drawable` is any id conforming to MTLDrawable; for a
// CAMetalDrawable pass ca_metal_drawable_id(d).
MTLC_EXTERN_C void
mtlc_command_buffer_present_drawable(struct mtlc_command_buffer self,
                                     void *drawable);

// -[MTLCommandBuffer commit].
MTLC_EXTERN_C void mtlc_command_buffer_commit(struct mtlc_command_buffer self);

// -[MTLCommandBuffer waitUntilCompleted].
MTLC_EXTERN_C void
mtlc_command_buffer_wait_until_completed(struct mtlc_command_buffer self);

// -- Render command encoder -------------------------------------------------

// -[MTLRenderCommandEncoder setRenderPipelineState:].
MTLC_EXTERN_C void mtlc_render_command_encoder_set_render_pipeline_state(
    struct mtlc_render_command_encoder self,
    struct mtlc_render_pipeline_state state);

// -[MTLRenderCommandEncoder setVertexBuffer:offset:atIndex:].
MTLC_EXTERN_C void mtlc_render_command_encoder_set_vertex_buffer(
    struct mtlc_render_command_encoder self, struct mtlc_buffer buffer,
    mtlc_uinteger offset, mtlc_uinteger index);

// -[MTLRenderCommandEncoder setVertexBytes:length:atIndex:] -- inline constant
// data (push constants).
MTLC_EXTERN_C void mtlc_render_command_encoder_set_vertex_bytes(
    struct mtlc_render_command_encoder self, const void *bytes,
    mtlc_uinteger length, mtlc_uinteger index);

// -[MTLRenderCommandEncoder setViewport:].
MTLC_EXTERN_C void
mtlc_render_command_encoder_set_viewport(struct mtlc_render_command_encoder self,
                                         struct mtlc_viewport viewport);

// -[MTLRenderCommandEncoder setDepthStencilState:].
MTLC_EXTERN_C void mtlc_render_command_encoder_set_depth_stencil_state(
    struct mtlc_render_command_encoder self,
    struct mtlc_depth_stencil_state state);

// -[MTLRenderCommandEncoder setScissorRect:].
MTLC_EXTERN_C void mtlc_render_command_encoder_set_scissor_rect(
    struct mtlc_render_command_encoder self, struct mtlc_scissor_rect rect);

// -[MTLRenderCommandEncoder drawPrimitives:vertexStart:vertexCount:].
MTLC_EXTERN_C void mtlc_render_command_encoder_draw_primitives(
    struct mtlc_render_command_encoder self,
    enum mtlc_primitive_type primitive_type, mtlc_uinteger vertex_start,
    mtlc_uinteger vertex_count);

// -[MTLRenderCommandEncoder
//   drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:].
MTLC_EXTERN_C void mtlc_render_command_encoder_draw_indexed_primitives(
    struct mtlc_render_command_encoder self,
    enum mtlc_primitive_type primitive_type, mtlc_uinteger index_count,
    enum mtlc_index_type index_type, struct mtlc_buffer index_buffer,
    mtlc_uinteger index_buffer_offset);

// -[MTLRenderCommandEncoder endEncoding].
MTLC_EXTERN_C void
mtlc_render_command_encoder_end_encoding(struct mtlc_render_command_encoder self);

// -- Resources --------------------------------------------------------------

// -[MTLBuffer contents] -- CPU-accessible pointer. NULL for private storage.
MTLC_EXTERN_C void *mtlc_buffer_contents(struct mtlc_buffer self);

// -[MTLBuffer length].
MTLC_EXTERN_C mtlc_uinteger mtlc_buffer_length(struct mtlc_buffer self);

// -[MTLTexture width].
MTLC_EXTERN_C mtlc_uinteger mtlc_texture_width(struct mtlc_texture self);

// -[MTLTexture height].
MTLC_EXTERN_C mtlc_uinteger mtlc_texture_height(struct mtlc_texture self);

// -- Shaders / pipeline state -----------------------------------------------

// -[MTLLibrary newFunctionWithName:]. Owned by the caller; nil if the entry
// point is not in the library.
MTLC_EXTERN_C struct mtlc_function
mtlc_library_new_function(struct mtlc_library self,
                          struct ns_string function_name);

// -- Descriptors ------------------------------------------------------------

// [[MTLCompileOptions alloc] init]. Owned by the caller.
MTLC_EXTERN_C struct mtlc_compile_options mtlc_compile_options_init(void);

// [[MTLRenderPipelineDescriptor alloc] init]. Owned by the caller.
MTLC_EXTERN_C struct mtlc_render_pipeline_descriptor
mtlc_render_pipeline_descriptor_init(void);

MTLC_EXTERN_C void mtlc_render_pipeline_descriptor_set_vertex_function(
    struct mtlc_render_pipeline_descriptor self, struct mtlc_function function);

MTLC_EXTERN_C void mtlc_render_pipeline_descriptor_set_fragment_function(
    struct mtlc_render_pipeline_descriptor self, struct mtlc_function function);

MTLC_EXTERN_C void mtlc_render_pipeline_descriptor_set_label(
    struct mtlc_render_pipeline_descriptor self, struct ns_string label);

MTLC_EXTERN_C void mtlc_render_pipeline_descriptor_set_vertex_descriptor(
    struct mtlc_render_pipeline_descriptor self,
    struct mtlc_vertex_descriptor vertex_descriptor);

MTLC_EXTERN_C void
mtlc_render_pipeline_descriptor_set_depth_attachment_pixel_format(
    struct mtlc_render_pipeline_descriptor self,
    enum mtlc_pixel_format format);

// -[MTLRenderPipelineDescriptor colorAttachments] (autoreleased). Never nil.
MTLC_EXTERN_C struct mtlc_render_pipeline_color_attachment_descriptor_array
mtlc_render_pipeline_descriptor_color_attachments(
    struct mtlc_render_pipeline_descriptor self);

// -- MTLVertexDescriptor ----------------------------------------------------

// +[MTLVertexDescriptor vertexDescriptor] (autoreleased). Never nil.
MTLC_EXTERN_C struct mtlc_vertex_descriptor mtlc_vertex_descriptor_new(void);

MTLC_EXTERN_C struct mtlc_vertex_attribute_descriptor_array
mtlc_vertex_descriptor_attributes(struct mtlc_vertex_descriptor self);

MTLC_EXTERN_C struct mtlc_vertex_buffer_layout_descriptor_array
mtlc_vertex_descriptor_layouts(struct mtlc_vertex_descriptor self);

// -objectAtIndexedSubscript:. Never nil for an in-range index.
MTLC_EXTERN_C struct mtlc_vertex_attribute_descriptor
mtlc_vertex_attribute_descriptor_array_object(
    struct mtlc_vertex_attribute_descriptor_array self, mtlc_uinteger index);

MTLC_EXTERN_C void mtlc_vertex_attribute_descriptor_set_format(
    struct mtlc_vertex_attribute_descriptor self,
    enum mtlc_vertex_format format);

MTLC_EXTERN_C void mtlc_vertex_attribute_descriptor_set_offset(
    struct mtlc_vertex_attribute_descriptor self, mtlc_uinteger offset);

MTLC_EXTERN_C void mtlc_vertex_attribute_descriptor_set_buffer_index(
    struct mtlc_vertex_attribute_descriptor self, mtlc_uinteger index);

// -objectAtIndexedSubscript:. Never nil for an in-range index.
MTLC_EXTERN_C struct mtlc_vertex_buffer_layout_descriptor
mtlc_vertex_buffer_layout_descriptor_array_object(
    struct mtlc_vertex_buffer_layout_descriptor_array self,
    mtlc_uinteger index);

MTLC_EXTERN_C void mtlc_vertex_buffer_layout_descriptor_set_stride(
    struct mtlc_vertex_buffer_layout_descriptor self, mtlc_uinteger stride);

MTLC_EXTERN_C void mtlc_vertex_buffer_layout_descriptor_set_step_function(
    struct mtlc_vertex_buffer_layout_descriptor self,
    enum mtlc_vertex_step_function step);

MTLC_EXTERN_C void mtlc_vertex_buffer_layout_descriptor_set_step_rate(
    struct mtlc_vertex_buffer_layout_descriptor self, mtlc_uinteger rate);

// -- Render pipeline colour attachments -------------------------------------

// -objectAtIndexedSubscript:. Never nil for an in-range index.
MTLC_EXTERN_C struct mtlc_render_pipeline_color_attachment_descriptor
mtlc_render_pipeline_color_attachment_descriptor_array_object(
    struct mtlc_render_pipeline_color_attachment_descriptor_array self,
    mtlc_uinteger index);

MTLC_EXTERN_C void mtlc_render_pipeline_color_attachment_descriptor_set_pixel_format(
    struct mtlc_render_pipeline_color_attachment_descriptor self,
    enum mtlc_pixel_format format);

// -- Render pass ------------------------------------------------------------

// +[MTLRenderPassDescriptor renderPassDescriptor] (autoreleased). Never nil.
MTLC_EXTERN_C struct mtlc_render_pass_descriptor
mtlc_render_pass_descriptor_new(void);

// -[MTLRenderPassDescriptor colorAttachments] (autoreleased). Never nil.
MTLC_EXTERN_C struct mtlc_render_pass_color_attachment_descriptor_array
mtlc_render_pass_descriptor_color_attachments(
    struct mtlc_render_pass_descriptor self);

// -[MTLRenderPassDescriptor depthAttachment] (autoreleased). Never nil.
MTLC_EXTERN_C struct mtlc_render_pass_depth_attachment_descriptor
mtlc_render_pass_descriptor_depth_attachment(
    struct mtlc_render_pass_descriptor self);

// -objectAtIndexedSubscript:. Never nil for an in-range index.
MTLC_EXTERN_C struct mtlc_render_pass_color_attachment_descriptor
mtlc_render_pass_color_attachment_descriptor_array_object(
    struct mtlc_render_pass_color_attachment_descriptor_array self,
    mtlc_uinteger index);

MTLC_EXTERN_C void mtlc_render_pass_color_attachment_descriptor_set_texture(
    struct mtlc_render_pass_color_attachment_descriptor self,
    struct mtlc_texture texture);

MTLC_EXTERN_C void mtlc_render_pass_color_attachment_descriptor_set_load_action(
    struct mtlc_render_pass_color_attachment_descriptor self,
    enum mtlc_load_action action);

MTLC_EXTERN_C void mtlc_render_pass_color_attachment_descriptor_set_store_action(
    struct mtlc_render_pass_color_attachment_descriptor self,
    enum mtlc_store_action action);

MTLC_EXTERN_C void mtlc_render_pass_color_attachment_descriptor_set_clear_color(
    struct mtlc_render_pass_color_attachment_descriptor self,
    struct mtlc_clear_color color);

MTLC_EXTERN_C void mtlc_render_pass_depth_attachment_descriptor_set_texture(
    struct mtlc_render_pass_depth_attachment_descriptor self,
    struct mtlc_texture texture);

MTLC_EXTERN_C void mtlc_render_pass_depth_attachment_descriptor_set_load_action(
    struct mtlc_render_pass_depth_attachment_descriptor self,
    enum mtlc_load_action action);

MTLC_EXTERN_C void mtlc_render_pass_depth_attachment_descriptor_set_store_action(
    struct mtlc_render_pass_depth_attachment_descriptor self,
    enum mtlc_store_action action);

MTLC_EXTERN_C void mtlc_render_pass_depth_attachment_descriptor_set_clear_depth(
    struct mtlc_render_pass_depth_attachment_descriptor self, double depth);

// -- MTLTextureDescriptor ---------------------------------------------------

// [[MTLTextureDescriptor alloc] init]. Owned by the caller.
MTLC_EXTERN_C struct mtlc_texture_descriptor mtlc_texture_descriptor_init(void);

// +[MTLTextureDescriptor
//   texture2DDescriptorWithPixelFormat:width:height:mipmapped:]
// (autoreleased). Never nil.
MTLC_EXTERN_C struct mtlc_texture_descriptor
mtlc_texture_descriptor_texture_2d(enum mtlc_pixel_format format,
                                   mtlc_uinteger width, mtlc_uinteger height,
                                   bool mipmapped);

MTLC_EXTERN_C void
mtlc_texture_descriptor_set_pixel_format(struct mtlc_texture_descriptor self,
                                         enum mtlc_pixel_format format);

MTLC_EXTERN_C void
mtlc_texture_descriptor_set_width(struct mtlc_texture_descriptor self,
                                  mtlc_uinteger width);

MTLC_EXTERN_C void
mtlc_texture_descriptor_set_height(struct mtlc_texture_descriptor self,
                                   mtlc_uinteger height);

MTLC_EXTERN_C void
mtlc_texture_descriptor_set_texture_type(struct mtlc_texture_descriptor self,
                                         enum mtlc_texture_type texture_type);

// `usage` is an OR of MTLC_TEXTURE_USAGE_* flags.
MTLC_EXTERN_C void
mtlc_texture_descriptor_set_usage(struct mtlc_texture_descriptor self,
                                  mtlc_uinteger usage);

// Takes the unshifted MTLC_STORAGE_MODE_* value, not the pre-shifted
// MTLC_RESOURCE_STORAGE_MODE_* one.
MTLC_EXTERN_C void
mtlc_texture_descriptor_set_storage_mode(struct mtlc_texture_descriptor self,
                                         enum mtlc_storage_mode mode);

// -- MTLDepthStencilDescriptor ----------------------------------------------

// [[MTLDepthStencilDescriptor alloc] init]. Owned by the caller.
MTLC_EXTERN_C struct mtlc_depth_stencil_descriptor
mtlc_depth_stencil_descriptor_init(void);

MTLC_EXTERN_C void mtlc_depth_stencil_descriptor_set_depth_compare_function(
    struct mtlc_depth_stencil_descriptor self,
    enum mtlc_compare_function func);

MTLC_EXTERN_C void mtlc_depth_stencil_descriptor_set_depth_write_enabled(
    struct mtlc_depth_stencil_descriptor self, bool enabled);

#endif // MTLC_METAL_H

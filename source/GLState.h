#pragma once

#include <FFGLSDK.h>

namespace radar
{
/**
    Everything of the host's that InitGL, ProcessOpenGL and DeInitGL touch,
    put back as it was: the fleet's `HostGLState`, saved on the way in and
    restored on every way out, the early failures included. Resolume renders
    the rest of the composition with whatever it finds, so a plugin that
    leaves a program, a texture or a framebuffer bound makes the NEXT effect
    in the chain look broken, which is where the bug report would come from.

    What the first guard (vectrix's, after `resolume-scopes`) left behind:
    `ffglex::Scoped*` reset to 0 on exit rather than to what was bound, so the
    host's program and the textures on units 0..3 came back as 0; the
    composite bound the host's framebuffer as the READ framebuffer too; and
    InitGL and DeInitGL had no guard at all, so building the quad (an ffglex
    VAO and VBO binding, each reset to 0) left the host's vertex array and
    array buffer at 0 (wetplate, toner and fax leaked exactly that). The fade
    and carry uploads also ran under the host's unpack state: a pixel unpack
    buffer turns their pointer into an offset into it, and a skip shifts them.

    It also gives the passes the state they assume: no blending, depth test,
    scissor or culling (any of which turns a full-screen pass into something
    else), texture unit 0 active, no pixel pack or unpack buffer, rows packed
    tightly from the first pixel. `kUnits` is the most any pass binds (the
    paint: phosphor, reflectivity, carry, kernel); the uploads bind on unit 0.
*/
struct HostGLState
{
	static constexpr int kUnits = 4;

	GLint viewport[ 4 ]      = {};
	GLfloat clearColour[ 4 ] = {};
	GLboolean blend = GL_FALSE, depthTest = GL_FALSE, scissorTest = GL_FALSE, cullFace = GL_FALSE;
	GLint blendSrcRGB = GL_ONE, blendDstRGB = GL_ZERO, blendSrcAlpha = GL_ONE, blendDstAlpha = GL_ZERO;
	GLint program = 0, vertexArray = 0, arrayBuffer = 0, packBuffer = 0, unpackBuffer = 0;
	GLint drawFramebuffer = 0, readFramebuffer = 0;
	GLint packAlignment = 4, packRowLength = 0, packSkipRows = 0, packSkipPixels = 0;
	GLint unpackAlignment = 4, unpackRowLength = 0, unpackSkipRows = 0, unpackSkipPixels = 0;
	GLint activeTexture      = GL_TEXTURE0;
	GLint textures[ kUnits ] = {};

	HostGLState()
	{
		glGetIntegerv( GL_VIEWPORT, viewport );
		glGetFloatv( GL_COLOR_CLEAR_VALUE, clearColour );
		blend       = glIsEnabled( GL_BLEND );
		depthTest   = glIsEnabled( GL_DEPTH_TEST );
		scissorTest = glIsEnabled( GL_SCISSOR_TEST );
		cullFace    = glIsEnabled( GL_CULL_FACE );
		glGetIntegerv( GL_BLEND_SRC_RGB, &blendSrcRGB );
		glGetIntegerv( GL_BLEND_DST_RGB, &blendDstRGB );
		glGetIntegerv( GL_BLEND_SRC_ALPHA, &blendSrcAlpha );
		glGetIntegerv( GL_BLEND_DST_ALPHA, &blendDstAlpha );
		glGetIntegerv( GL_CURRENT_PROGRAM, &program );
		glGetIntegerv( GL_VERTEX_ARRAY_BINDING, &vertexArray );
		glGetIntegerv( GL_ARRAY_BUFFER_BINDING, &arrayBuffer );
		glGetIntegerv( GL_PIXEL_PACK_BUFFER_BINDING, &packBuffer );
		glGetIntegerv( GL_PIXEL_UNPACK_BUFFER_BINDING, &unpackBuffer );
		glGetIntegerv( GL_DRAW_FRAMEBUFFER_BINDING, &drawFramebuffer );
		glGetIntegerv( GL_READ_FRAMEBUFFER_BINDING, &readFramebuffer );
		glGetIntegerv( GL_PACK_ALIGNMENT, &packAlignment );
		glGetIntegerv( GL_PACK_ROW_LENGTH, &packRowLength );
		glGetIntegerv( GL_PACK_SKIP_ROWS, &packSkipRows );
		glGetIntegerv( GL_PACK_SKIP_PIXELS, &packSkipPixels );
		glGetIntegerv( GL_UNPACK_ALIGNMENT, &unpackAlignment );
		glGetIntegerv( GL_UNPACK_ROW_LENGTH, &unpackRowLength );
		glGetIntegerv( GL_UNPACK_SKIP_ROWS, &unpackSkipRows );
		glGetIntegerv( GL_UNPACK_SKIP_PIXELS, &unpackSkipPixels );
		glGetIntegerv( GL_ACTIVE_TEXTURE, &activeTexture );
		for( int u = 0; u < kUnits; ++u )
		{
			glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + u ) );
			glGetIntegerv( GL_TEXTURE_BINDING_2D, &textures[ u ] );
		}
		glActiveTexture( GL_TEXTURE0 );

		glDisable( GL_BLEND );
		glDisable( GL_DEPTH_TEST );
		glDisable( GL_SCISSOR_TEST );
		glDisable( GL_CULL_FACE );
		glBindBuffer( GL_PIXEL_PACK_BUFFER, 0 );
		glBindBuffer( GL_PIXEL_UNPACK_BUFFER, 0 );
		pixelStore( 4, 0, 0, 0, 4, 0, 0, 0 );
	}

	~HostGLState()
	{
		for( int u = kUnits - 1; u >= 0; --u )
		{
			glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + u ) );
			glBindTexture( GL_TEXTURE_2D, static_cast< GLuint >( textures[ u ] ) );
		}
		glActiveTexture( static_cast< GLenum >( activeTexture ) );
		glUseProgram( static_cast< GLuint >( program ) );
		glBindVertexArray( static_cast< GLuint >( vertexArray ) );
		glBindBuffer( GL_ARRAY_BUFFER, static_cast< GLuint >( arrayBuffer ) );
		glBindBuffer( GL_PIXEL_PACK_BUFFER, static_cast< GLuint >( packBuffer ) );
		glBindBuffer( GL_PIXEL_UNPACK_BUFFER, static_cast< GLuint >( unpackBuffer ) );
		glBindFramebuffer( GL_DRAW_FRAMEBUFFER, static_cast< GLuint >( drawFramebuffer ) );
		glBindFramebuffer( GL_READ_FRAMEBUFFER, static_cast< GLuint >( readFramebuffer ) );
		pixelStore( packAlignment, packRowLength, packSkipRows, packSkipPixels, unpackAlignment, unpackRowLength, unpackSkipRows,
		            unpackSkipPixels );
		glViewport( viewport[ 0 ], viewport[ 1 ], viewport[ 2 ], viewport[ 3 ] );
		glClearColor( clearColour[ 0 ], clearColour[ 1 ], clearColour[ 2 ], clearColour[ 3 ] );
		glBlendFuncSeparate( static_cast< GLenum >( blendSrcRGB ), static_cast< GLenum >( blendDstRGB ),
		                     static_cast< GLenum >( blendSrcAlpha ), static_cast< GLenum >( blendDstAlpha ) );
		set( GL_BLEND, blend );
		set( GL_DEPTH_TEST, depthTest );
		set( GL_SCISSOR_TEST, scissorTest );
		set( GL_CULL_FACE, cullFace );
	}

	HostGLState( const HostGLState& )            = delete;
	HostGLState& operator=( const HostGLState& ) = delete;

private:
	static void set( GLenum cap, GLboolean on )
	{
		if( on )
			glEnable( cap );
		else
			glDisable( cap );
	}
	static void pixelStore( GLint packAlign, GLint packRow, GLint packRows, GLint packPixels, GLint unpackAlign, GLint unpackRow,
	                        GLint unpackRows, GLint unpackPixels )
	{
		glPixelStorei( GL_PACK_ALIGNMENT, packAlign );
		glPixelStorei( GL_PACK_ROW_LENGTH, packRow );
		glPixelStorei( GL_PACK_SKIP_ROWS, packRows );
		glPixelStorei( GL_PACK_SKIP_PIXELS, packPixels );
		glPixelStorei( GL_UNPACK_ALIGNMENT, unpackAlign );
		glPixelStorei( GL_UNPACK_ROW_LENGTH, unpackRow );
		glPixelStorei( GL_UNPACK_SKIP_ROWS, unpackRows );
		glPixelStorei( GL_UNPACK_SKIP_PIXELS, unpackPixels );
	}
};

/// Unbind texture units 1 .. count-1 by hand, leaving unit 0 active.
///
/// Call it after the draw, inside the scope of a pass that binds THREE or
/// more units. Every `ffglex::Scoped2DTextureBinding` clears to 0 on exit on
/// whichever unit is active THEN, and every `ScopedSamplerActivation` sets
/// unit 0 on exit -- so unwinding three interleaved pairs clears unit 2, sets
/// unit 0, and then "clears unit 1" on unit 0. Unit 1 stays bound into the
/// host's context, and after DeInitGL it is a deleted texture. Two pairs
/// happen to unwind correctly, which is why the pattern looked safe.
inline void releaseTextureUnits( int count )
{
	for( int unit = count - 1; unit >= 1; --unit )
	{
		glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
		glBindTexture( GL_TEXTURE_2D, 0 );
	}
	glActiveTexture( GL_TEXTURE0 );
}

/// Unbind texture units 0 .. count-1 and leave unit 0 active. For a pass
/// that binds its units by hand -- the march and the composite bind up to
/// eight, far past what the scoped bindings can unwind (see above).
inline void unbindTextureUnits( int count )
{
	for( int unit = count - 1; unit >= 0; --unit )
	{
		glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
		glBindTexture( GL_TEXTURE_2D, 0 );
	}
}

/// Bind `texture` to `unit` by hand.
inline void bindUnit( int unit, GLuint texture )
{
	glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
	glBindTexture( GL_TEXTURE_2D, texture );
}

/// Additive. The sheet's segments are splatted with this: emission adds.
inline void setAdditiveBlend()
{
	glEnable( GL_BLEND );
	glBlendFunc( GL_ONE, GL_ONE );
}

/// Premultiplied "over", for putting a finished image onto the output.
inline void setOverBlend()
{
	glEnable( GL_BLEND );
	glBlendFunc( GL_ONE, GL_ONE_MINUS_SRC_ALPHA );
}

} // namespace radar

#pragma once

#include <FFGLSDK.h>

namespace isohypse
{
/**
    Everything of the host's that InitGL, ProcessOpenGL and DeInitGL touch,
    saved on the way in and put back on every way out, the early failures
    included: the fleet's `HostGLState`.

    radar's `SavedGLState` (vectrix's, from `resolume-scopes`) put back the
    blend, the viewport, the clear colour, the vertex array, the array buffer
    and the active unit, and only around ProcessOpenGL. What it left the host:
    the program and the textures on units 0 to 2 at 0 (`ScopedShaderBinding`
    and the passes' own unbinding reset to 0 rather than to what was bound),
    the READ framebuffer moved to the host's draw one (the composite binds
    GL_FRAMEBUFFER), and from InitGL the vertex array and array buffer at 0
    (`FFGLScreenQuad::Initialise` binds both through scopes that reset to 0:
    wetplate's, toner's and fax's leak exactly).

    It also gives the passes the state they assume, whatever the host left:
    no blending, no depth test, no scissor, no culling, every colour channel
    written, and no pixel pack or unpack buffer with rows packed. Any of those
    turns a full-screen pass into something else -- a blend adds the map into
    what the buffer held, a scissor cuts the composite to its box, a host's
    unpack buffer makes a world's upload read from an offset into it.
*/
struct HostGLState
{
	/// The composite binds units 0, 1 and 2; every other pass unit 0.
	static constexpr int kUnits = 3;

	GLint viewport[ 4 ]      = {};
	GLfloat clearColour[ 4 ] = {};
	GLboolean blend = GL_FALSE, depthTest = GL_FALSE, scissorTest = GL_FALSE, cullFace = GL_FALSE;
	GLboolean programPointSize = GL_FALSE;
	GLboolean colourMask[ 4 ]  = { GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE };
	GLint blendSrcRGB = GL_ONE, blendDstRGB = GL_ZERO, blendSrcAlpha = GL_ONE, blendDstAlpha = GL_ZERO;
	GLint program = 0, vertexArray = 0, arrayBuffer = 0, packBuffer = 0, unpackBuffer = 0;
	GLint drawFramebuffer = 0, readFramebuffer = 0;
	GLint packAlignment = 4, packRowLength = 0, unpackAlignment = 4, unpackRowLength = 0;
	GLint activeTexture = GL_TEXTURE0;
	GLint textures[ kUnits ] = {};

	HostGLState()
	{
		glGetIntegerv( GL_VIEWPORT, viewport );
		//The passes clear their buffers with their own colour; a host that
		//clears with its colour after we return would otherwise clear to ours.
		glGetFloatv( GL_COLOR_CLEAR_VALUE, clearColour );
		blend            = glIsEnabled( GL_BLEND );
		depthTest        = glIsEnabled( GL_DEPTH_TEST );
		scissorTest      = glIsEnabled( GL_SCISSOR_TEST );
		cullFace         = glIsEnabled( GL_CULL_FACE );
		programPointSize = glIsEnabled( GL_PROGRAM_POINT_SIZE );
		glGetBooleanv( GL_COLOR_WRITEMASK, colourMask );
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
		glGetIntegerv( GL_UNPACK_ALIGNMENT, &unpackAlignment );
		glGetIntegerv( GL_UNPACK_ROW_LENGTH, &unpackRowLength );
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
		glColorMask( GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE );
		glBindBuffer( GL_PIXEL_PACK_BUFFER, 0 );
		glBindBuffer( GL_PIXEL_UNPACK_BUFFER, 0 );
		glPixelStorei( GL_PACK_ROW_LENGTH, 0 );
		glPixelStorei( GL_UNPACK_ROW_LENGTH, 0 );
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
		glPixelStorei( GL_PACK_ALIGNMENT, packAlignment );
		glPixelStorei( GL_PACK_ROW_LENGTH, packRowLength );
		glPixelStorei( GL_UNPACK_ALIGNMENT, unpackAlignment );
		glPixelStorei( GL_UNPACK_ROW_LENGTH, unpackRowLength );
		glViewport( viewport[ 0 ], viewport[ 1 ], viewport[ 2 ], viewport[ 3 ] );
		glClearColor( clearColour[ 0 ], clearColour[ 1 ], clearColour[ 2 ], clearColour[ 3 ] );
		glColorMask( colourMask[ 0 ], colourMask[ 1 ], colourMask[ 2 ], colourMask[ 3 ] );
		glBlendFuncSeparate( static_cast< GLenum >( blendSrcRGB ), static_cast< GLenum >( blendDstRGB ),
		                     static_cast< GLenum >( blendSrcAlpha ), static_cast< GLenum >( blendDstAlpha ) );
		set( GL_BLEND, blend );
		set( GL_DEPTH_TEST, depthTest );
		set( GL_SCISSOR_TEST, scissorTest );
		set( GL_CULL_FACE, cullFace );
		set( GL_PROGRAM_POINT_SIZE, programPointSize );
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
/// that binds its units by hand -- the passes here bind up to
/// four, far past what the scoped bindings can unwind (see above).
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

/// Additive. The stars are splatted into the exposure with this: light adds.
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

} // namespace isohypse

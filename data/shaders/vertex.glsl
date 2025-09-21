#version 330
uniform mat4 mMV;
uniform mat4 mProj;
uniform mat4 mNormal;
uniform mat4 mDepthBias;

in vec3 vPos;
in vec3 vColor;
in vec2 vTex;
in vec3 vNormal;

out vec3 vFPos;
out vec3 vFDepthCoord;
out vec3 vFColor;
out vec2 vFTex;
out vec3 vFNormal;

void main()
{
	vFColor = vColor;
	vFTex = vTex;
	vFPos = (mMV * vec4(vPos, 1.0)).xyz;
	vFDepthCoord = (mDepthBias * vec4(vPos, 1.0)).xyz;
	vFNormal = (mNormal * vec4(vNormal, 1.0)).xyz;
	gl_Position = mProj * mMV * vec4(vPos, 1.0);
}
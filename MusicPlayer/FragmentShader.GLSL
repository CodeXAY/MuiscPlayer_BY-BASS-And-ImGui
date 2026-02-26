#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

// texture samplers
uniform sampler2D texture1;
uniform float radius;

void main()
{
	// linearly interpolate between both textures (80% container, 20% awesomeface)
	vec2 center = vec2(0.5,0.5);
	float dist = length(TexCoord-center);
	if(dist>radius)
	{
		discard;
	}

	FragColor =texture(texture1, TexCoord);
}
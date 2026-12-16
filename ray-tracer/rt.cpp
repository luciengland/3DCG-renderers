/// include image write library and enable it
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include "Vector3.hpp"
#include "triangle.hpp"
#include "file_util.h"
using namespace std;

/// set width/height of output image
const int width = 640;
const int height = 640;

/// array to store RGB values for every pixel
unsigned char pixels[width * height * 3];

/// store all triangles in scene
vector<Triangle> triangles;

/// set default background color
Vector3 background_color = Vector3{70,70,70};

/// find distance to closest triangle intersected by a ray
/// returns infinity if no intersection found
float trace_ray_distance(Vector3 origin, Vector3 direction)
/// origin: starting point of ray
/// direction: direction ray travels
{
  /// initialize closest intersection distance
  float closest_t = INFINITY;
  /// check ray against every triangle in scene
  for (const Triangle &triangle : triangles)
  {


    /// skip degenerate triangles
    if (triangle.is_degenerate)
    {
      continue;
    }
    /// get surface normal
    Vector3 surface_normal = triangle.surface_normal;    /// "abc"
  
    /// calculate offset for triangle's plane equation (d in plane equation ax + by + cz + d = 0)
    float d_plane_offset = -surface_normal.dot(triangle.vertex1);    /// "d"

    /// since surface_normal.dot(direction) can be 0 and can't divide by 0
    /// calculate denominator for ray-plane intersection
    float denominator = surface_normal.dot(direction);
    /// skip triangle if ray parallel to its surface
    if(std::abs(denominator) < 0.000001f)
    {
      continue;
    }

    /// calculate distance to intersection w/ triangle's plane
    float t_intersection = -(surface_normal.dot(origin) + d_plane_offset) / denominator;

    /// skip invalid intersections, farther intersections, or intersections behind ray
    /// std::isfinite() checkes that intersection distance is finite 
    if (!std::isfinite(t_intersection) || t_intersection > closest_t || t_intersection <= 0)
    {
      continue;
    }

    /// calculate 3D coordinates of intersection point
    Vector3 intersection_point = direction * t_intersection + origin;
    /// calculate vectors from triangle vertex to collision point
    Vector3 point_to_v1 = intersection_point - triangle.vertex1;
    Vector3 point_to_v2 = intersection_point - triangle.vertex2;
    Vector3 point_to_v3 = intersection_point - triangle.vertex3;
    /// get precomputed total area of triangle
    float total_triangle_area = triangle.total_area;
    /// calculate areas of 3 smaller triangles formed by intersection point/original vertices
    float area_one = point_to_v2.cross(point_to_v3).length()/2;
    float area_two = point_to_v3.cross(point_to_v1).length()/2;
    float area_three = point_to_v1.cross(point_to_v2).length()/2;
    /// calculate each smaller triangle's proportion of total area (barycentric coordinates)
    float weight_one = area_one / total_triangle_area;
    float weight_two = area_two / total_triangle_area;
    float weight_three = area_three / total_triangle_area;

    /// sum proportions and compare against 1 to determine if inside triangle
    float weight_sum = weight_one + weight_two + weight_three;
    float weight_diff = abs(1-weight_sum);

    /// if sum differs from 1, intersection point is outside triangle
    if (weight_diff > 0.00001)
    {
        /// intersection point outside triangle
    }
    else
    {
        /// intersection point is inside triangle
        /// update closest distance
        closest_t = t_intersection;
    }
  } /// end for loop

  /// return closest intersection distance found
  return closest_t;
}


/// trace ray thru scene & calculate its resulting color
/// bounces = remaining ray tracing depth
Vector3 trace_ray(Vector3 origin, Vector3 direction, int bounces = 3)
{
  /// stop tracing reflections when no bounces remain
  if (bounces <= 0)
    return background_color;
  
  /// initialize closest intersection distance
  float closest_t = INFINITY;

  /// store info about closest intersecting triangle
  bool hit_found = false;
  Vector3 closest_intersection_point = Vector3{0,0,0};
  Vector3 closest_surface_normal = Vector3{0,0,0};
  /// store shading normal of closest intersecting triangle
  Vector3 closest_shading_normal = Vector3{0,0,0};
  /// store surface info of closest intersecting triangle
  Vector3 closest_base_color = Vector3{255,255,255};
  float closest_reflectivity = 0.2f;
  /// store specular info of closest intersecting triangle
  float closest_specular_strength = 0.0f;
  float closest_specular_size = 32.0f;

  /// check ray intersection against every triangle 
 for (const Triangle &triangle : triangles)
  {
    /// skip degenerate triangles
    if (triangle.is_degenerate)
    {
      continue;
    }
    /// get precomputed surface normal
    Vector3 surface_normal = triangle.surface_normal;    /// "abc"

    /// ensure surface normal faces against incoming ray
    if (surface_normal.dot(direction) > 0.0f)
    {
      /// flips surface normal if pointing same way as incoming ray
      surface_normal = surface_normal * -1.0f;
    }

    /// calculate offset for triangle's plane equation (d in plane equation ax + by + cz + d = 0)
    float d_plane_offset = -surface_normal.dot(triangle.vertex1);    /// "d"

    /// since surface_normal.dot(direction) can be 0 and can't divide by 0
    /// calculate denominator for ray-plane intersection
    float denominator = surface_normal.dot(direction);
    /// skip triangle if ray parallel to its surface
    if(std::abs(denominator) < 0.000001f)
    {
      continue;
    }
    /// calculate distance to intersection w/ triangle's plane
    float t_intersection = -(surface_normal.dot(origin) + d_plane_offset) / denominator;

    /// skip invalid intersections, farther intersections, or intersections behind ray
    /// std::isfinite() checkes that intersection distance is finite 
    if (!std::isfinite(t_intersection) || t_intersection > closest_t || t_intersection <= 0)
    {
      continue;
    }

    /// calculate 3D coordinates of intersection point
    Vector3 intersection_point = direction * t_intersection + origin;
    /// calculate vectors from triangle vertex to collision point
    Vector3 point_to_v1 = intersection_point - triangle.vertex1;
    Vector3 point_to_v2 = intersection_point - triangle.vertex2;
    Vector3 point_to_v3 = intersection_point - triangle.vertex3;
    /// get precomputed total area of triangle
    float total_triangle_area = triangle.total_area;
    /// calculate areas of 3 smaller triangles formed by intersection point/original vertices
    float area_one = point_to_v2.cross(point_to_v3).length()/2;
    float area_two = point_to_v3.cross(point_to_v1).length()/2;
    float area_three = point_to_v1.cross(point_to_v2).length()/2;
    /// calculate each smaller triangle's proportion of total area (barycentric coordinates)
    float weight_one = area_one / total_triangle_area;
    float weight_two = area_two / total_triangle_area;
    float weight_three = area_three / total_triangle_area;
    /// sum proportions and compare against 1 to determine if inside triangle
    float weight_sum = weight_one + weight_two + weight_three;
    float weight_diff = abs(1-weight_sum);
    /// if sum differs from 1, intersection point is outside triangle
    if (weight_diff > 0.00001)
    {
        /// intersection point outside triangle
    }
    else
    {
        /// intersection point is inside triangle
        /// update closest distance
        closest_t = t_intersection;

        /// store info about closest intersection
        hit_found = true;
        closest_intersection_point = intersection_point;
        closest_surface_normal = surface_normal;
        /// geo normal as default shading normal
        closest_shading_normal = surface_normal;

        /// interpolate vertex normals if available
        if (triangle.has_vertex_normals)
        {
          /// N = w_1 * N_1 + w_2 * N_2 + w_3 * N_3
          Vector3 interpolated_normal = triangle.normal1 * weight_one + 
                  triangle.normal2 * weight_two + triangle.normal3 * weight_three;
          /// ensure interpolated normal has valid magnitude
          if (interpolated_normal.length() > 0.000001f)
          {
            /// normalize interpolated normal
            interpolated_normal = interpolated_normal.normalize();

            /// ensure interpolated normal faces same as surface normal
            if (interpolated_normal.dot(surface_normal) < 0.0f)
            {
              interpolated_normal = interpolated_normal * -1.0f;
            }
            /// store interpolated normal for shading
            closest_shading_normal = interpolated_normal;
          }
        }

        /// store surface info of closest intersecting triangle
        closest_base_color = triangle.base_color;
        closest_reflectivity = triangle.reflectivity;
        /// get specular info of closest intersecting triangle
        closest_specular_strength = triangle.specular_strength;
        closest_specular_size = triangle.specular_size;
    }
  }   /// end for loop

  /// return background color if ray doesn't intersect any triangle
  if (!hit_found)
  {
    return background_color;
  }

  /// get base color of closest intersecting triangle
  Vector3 base_color = closest_base_color;
  /// get reflectivity of closest intersecting triangle
  float reflectivity = closest_reflectivity;
  /// define direction from surface toward light source
  Vector3 light_direction = Vector3{1,-0.5f,1}.normalize();
  /// calculate ambient lighting 
  Vector3 ambient = base_color * 0.1;

  /// calculate diffuse lighting
  float diffuse_strength = max(0.f, light_direction.dot(closest_shading_normal));
  /// apply diffuse lighting intensity to base color
  Vector3 diffuse = base_color * diffuse_strength;

  /// calculate direction from intersection point toward viewer
  Vector3 view_direction = direction * -1.0f;
  /// calculate direction of light reflected off surface ( R = 2(N dot L)N - L )
  Vector3 reflected_light_direction = closest_shading_normal * 2 * closest_shading_normal.dot(light_direction) - light_direction;

  
  float specular_intensity = 0.0f;
  /// calculate intensity of specular highlight
  if (closest_shading_normal.dot(light_direction) > 0.0f)
  {
    /// phong specular lighting formula: I_s = k_s max(0, R dot V)^n
    specular_intensity = closest_specular_strength * pow(max(0.0f, reflected_light_direction.dot(view_direction)), closest_specular_size);
  }
  /// calculate specular color 
  Vector3 specular_color = Vector3{255,255,255} * specular_intensity;

  /// cast shadow ray toward light source
  if (trace_ray_distance(closest_intersection_point + light_direction * 0.00001, light_direction) != INFINITY)
  {
    /// if light obstructed, remove diffuse/specular light
    diffuse = Vector3{0,0,0};
    specular_color = Vector3{0,0,0};
  }
  /// initialize reflected color to black
  Vector3 reflection_color = Vector3{0,0,0};

  /// only trace reflected rays if surface is reflective
  if (reflectivity > 0.0f) 
  {
    /// calculate reflected ray direction (R = D - 2(N dot D)N)
    Vector3 reflection_direction = direction - closest_surface_normal * 2 * closest_surface_normal.dot(direction);

    /// offset reflection away from surface
    Vector3 reflection_origin = closest_intersection_point + reflection_direction * 0.0001f;

    /// recursively trace reflected ray, reduce remaining depth, scale color
    reflection_color = trace_ray(reflection_origin, reflection_direction, bounces - 1) * reflectivity;
    
    /// color_final = (1 - reflectivity)(color_ambient + color_diffuse + color_specular) + color_reflected
    /// scale lighting
    diffuse *= (1.0f - reflectivity);
    ambient *= (1.0f - reflectivity);
    specular_color *= (1.0f - reflectivity);
  }
  /// combine ambient, diffuse, reflected colors
  Vector3 final_color = ambient + diffuse + specular_color + reflection_color;
  /// return final ray color
  return final_color;

} /// end trace_ray()

/// load obj file and return triangles w/ surface info
vector<Triangle> parse_obj(const string& path, Vector3 base_color = Vector3{255,255,255}, 
                float reflectivity = 0.2f, float specular_strength = 0.5f, float specular_size = 32.0f)
{
  /// store loaded triangles
  vector<Triangle> loaded_triangles;
  /// read all lines from OBJ file into vector of strings
  std::vector<std::string> lines = readLines(path);
  /// store vertex positions ("v")
  vector<Vector3> vertices;
  /// store texture coordinates ("vt")
  vector<Vector3> texture_coords;
  /// store vertex normals ("vn")
  vector<Vector3> vertex_normals;

  /// loop thru each line of OBJ file
  for (int i=0; i < lines.size(); i++)
  {
    /// get current line
    string line = lines[i];
    /// split line into individual strings using spaces
    vector<string> record = split(line, ' ');
    /// skip empty lines
    if (record.empty() || record[0].empty())
    {
      continue;
    }
    /// if start with "v"/defines a vertex
    if (record[0] == "v")
    {
      /// convert vertex coordinate strings to float
      float x = stof(record[1]);
      float y = stof(record[2]);
      float z = stof(record[3]);
      /// create Vector3 object using vertex coordinates
      Vector3 vertex = Vector3{x,y,z};
      /// add vertex to vector of vertices
      vertices.push_back(vertex);

    }
    /// if start with "vt"/texture coordinate
    else if (record[0] == "vt")
    {
      /// convert texture coordinate to float
      float u = stof(record[1]);
      float v = stof(record[2]);
      /// create texture coordinate 
      Vector3 texture_coord = Vector3{u,v,0};
      /// store texture coordinate
      texture_coords.push_back(texture_coord);
    }
    /// if start with "vn"/vertex normal
    else if (record[0] == "vn")
    {
      /// convert normal coordinate to float
      float x = stof(record[1]);
      float y = stof(record[2]);
      float z = stof(record[3]);
      /// create vertex normal
      Vector3 vertex_normal = Vector3{x,y,z};
      /// store vertex normal
      vertex_normals.push_back(vertex_normal);
    }
    /// if start with "f"/defines a face
    else if (record[0] == "f")
    {
      /// store vertex position indices for current face
      vector<int> face_vertex_indices;
      /// store texture coordinate indices for current face
      vector<int> face_texture_indices;
      /// store vertex normal indices for current face
      vector<int> face_normal_indices;
      /// loop thru each vertex in face record (start index 1 bc index 0 is f)
      for (int j = 1; j < record.size(); j++)
      {
        /// split face into vertex/texture/normal
        vector<string> face_values = split(record[j], '/');
        /// convert 1-based indices to 0-based vector
        int vertex_index = stoi(face_values[0]) - 1;
        /// initialize optional indices
        int texture_index = -1;
        int normal_index = -1;
        /// get texture index if there is one
        if (face_values.size() > 1 && !face_values[1].empty())
        {
          texture_index = stoi(face_values[1]) -1;
        }
        /// get normal index if there is one
        if (face_values.size() > 2 && !face_values[2].empty())
        {
          normal_index = stoi(face_values[2]) -1;
        }

        /// add index to corresponding face vector
        face_vertex_indices.push_back(vertex_index);
        face_texture_indices.push_back(texture_index);
        face_normal_indices.push_back(normal_index);
      }
      /// convert face into triangle
      for (int j = 1; j +1 < face_vertex_indices.size(); j++)
      {
        /// get vertex position using face vertex indices
        Vector3 v1 = vertices[face_vertex_indices[0]];
        Vector3 v2 = vertices[face_vertex_indices[j]];
        Vector3 v3 = vertices[face_vertex_indices[j + 1]];
        /// create triangle with vertices and surface info
        Triangle triangle = Triangle{v1, v2, v3, base_color, reflectivity, specular_strength, specular_size};
        
        /// get normal indices for each vertex
        int n1 = face_normal_indices[0];
        int n2 = face_normal_indices[j];
        int n3 = face_normal_indices[j + 1];

        /// check all 3 normal indices valid
        if (n1 >= 0 && n1 < vertex_normals.size() &&
            n2 >= 0 && n2 < vertex_normals.size() &&
            n3 >= 0 && n3 < vertex_normals.size())
          {
            /// assign vertex normals to triangle
            triangle.normal1 = vertex_normals[n1];
            triangle.normal2 = vertex_normals[n2];
            triangle.normal3 = vertex_normals[n3];
            /// indicate triangle has vertex normals
            triangle.has_vertex_normals = true;
          }
        /// add triangle to triangle vector
        loaded_triangles.push_back(triangle);
      }
    }
  } 
  return loaded_triangles;
} /// end parse_obj()


/// load OBJ and add triangles to scene 
void add_object(const string& path, Vector3 base_color = Vector3{255,255,255}, 
  float reflectivity = 0.2f, Vector3 position = Vector3{0,0,0}, 
  float specular_strength = 0.5f, float specular_size = 32.0f)
{
  /// load triangles from OBJ w/ surface info
  vector<Triangle> object_triangles = parse_obj(path, base_color, reflectivity, specular_strength, specular_size);

  /// translate triangle vertices by position offset
  for (Triangle &triangle : object_triangles)
  {
    triangle.vertex1 += position;
    triangle.vertex2 += position;
    triangle.vertex3 += position;
  }

  /// add object triangles to scene 
  triangles.insert(triangles.end(), object_triangles.begin(), object_triangles.end());
} /// end add_object()

/// add ground plane to scene
void add_ground_plane()
{
  /// 4 vertices of ground plane
  Vector3 v1 = Vector3{-6,-6,0};
  Vector3 v2 = Vector3{6,-6,0};
  Vector3 v3 = Vector3{6,6,0};
  Vector3 v4 = Vector3{-6,6,0};

  /// surface info for ground plane
  Vector3 base_color = Vector3{55,55,55};
  float reflectivity = 0.5f;

  Triangle triangle1 = Triangle{v1, v2, v3, base_color, reflectivity};
  Triangle triangle2 = Triangle{v1, v3, v4, base_color, reflectivity};

  triangles.push_back(triangle1);
  triangles.push_back(triangle2);
}

/// precompute triangle properties before rendering
void precompute_triangle_properties()
{
  /// loop thru all triangles in scene
  for (Triangle &triangle : triangles)
  {
    /// calculate and store triangle edge vectors
    Vector3 edge1 = triangle.vertex1 - triangle.vertex2;
    Vector3 edge2 = triangle.vertex3 - triangle.vertex2;
    /// calculate cross product and its magnitude
    Vector3 cross_product = edge2.cross(edge1);
    float cross_length = cross_product.length();
    /// check if triangle is degnerate
    triangle.is_degenerate = cross_length < 0.000001f;
    /// skip if degenerate
    if (triangle.is_degenerate)
    {
      continue;
    }
    /// calculate/store surface normal and total triangle area
    triangle.surface_normal = cross_product.normalize();
    triangle.total_area = cross_length / 2.0f;
  }
}

/// cast camera rays and store rendered colors in pixel array
void render_image()
{
  /// define position, target view, up direction of camera
  Vector3 cam_origin = Vector3{9.5f, 0, 3.5f};
  Vector3 cam_lookat = Vector3{0, 0, 0.5f};
  Vector3 cam_up = Vector3{0, 0, 1};
  
  /// calculate camera's orientation
  /// z-axis = | look_at - look_from |
  /// y-axis = look_up
  /// x-axis = z-axis cross y-axis
  Vector3 camera_forward = (cam_lookat - cam_origin).normalize();
  Vector3 camera_right = camera_forward.cross(cam_up).normalize();
  Vector3 camera_up = camera_right.cross(camera_forward).normalize();


  /// loop thru each row of pixels from top to bottom
  for (int y = 0; y < height; y++)
  {
    /// print rendering progress
    cout << "\rRendering: " << (y+1) * 100 / height << "%" << flush;
    /// loop thru each pixel in current row from left to right
    for (int x = 0; x < width; x++)
    {
        /// calculate pixel's starting position in RGB array
        int pixel_index = y * width * 3 + x * 3;

        /// map pixel coordinates onto camera plane
        float screen_x = x / (float)width * 2 - 1;
        float screen_y = -(y / (float)height * 2 - 1);

        /// calculate ray direction
        Vector3 ray_direction = camera_forward * 3.0f + camera_right * screen_x + camera_up * screen_y;

        /// normalize direction vector to unit length
        Vector3 normalized_ray = ray_direction.normalize();
        /// trace ray to determine pixel color
        Vector3 color = trace_ray(cam_origin, normalized_ray);

        /// clamp RGB components to valid color range
        /// b/c final_color calculation can > 255
        unsigned char r = std::clamp(color.x, 0.0f, 255.0f);
        unsigned char g = std::clamp(color.y, 0.0f, 255.0f);
        unsigned char b = std::clamp(color.z, 0.0f, 255.0f);
        
        /// store RGB values in pixel array
        pixels[pixel_index] = r;
        pixels[pixel_index + 1] = g;
        pixels[pixel_index + 2] = b;
    }
  }
} /// end render_image()

/// ---------------------------------- MAIN -----------------------------------
int main()
{
  // add_object("smooth_monkey.obj", Vector3{50,120,255}, 0.2f, Vector3{-1.5f,0,0}, 0.8f, 16.0f);

  /// load duck model on left
  add_object("duck.obj", Vector3{255,220,50}, 0.1f, Vector3{0,-1.5f,0}, 0.5f, 32.0f);
  /// load blue monkey on right
  add_object("monkey.obj", Vector3{50,120,255}, 0.2f, Vector3{0,1.5f,0}, 0.8f, 16.0f);
  /// reflective ground
  add_ground_plane();

  // print number of triangles from OBJ file
  cout << "Triangles loaded: " << triangles.size() << endl;
  /// precompute triangle properties
  precompute_triangle_properties();
  /// render into pixel array
  render_image();
  cout << endl; /// new line
  /// save completed pixel array as PNG image
  stbi_write_png("image1.png", width, height, 3, pixels, width * 3);

  /// program end successfully
  return 0;
}  


"""Headless timing/data checks; packaged Tk render/seek test is in --self-test."""
import gzip,math,pathlib,tempfile,unittest
from replay import load_log,sample_index,drift
HEADER='sim_s,x_m,y_m,body_heading_rad,vx_body_m_s,vy_body_m_s,throttle,brake,steer_cmd\n'
class ReplayChecks(unittest.TestCase):
    def test_boundaries(self):
        ts=[2,2.01,2.08]
        for t,i in [(-1,0),(2,0),(2.009,0),(2.01,1),(2.07,1),(2.08,2),(99,2)]:self.assertEqual(sample_index(ts,t),i)
    def test_angles(self):
        self.assertEqual(drift({'vx_body_m_s':10,'vy_body_m_s':10}),45)
        self.assertEqual(drift({'vx_body_m_s':10,'vy_body_m_s':-10}),-45)
        self.assertIsNone(drift({'vx_body_m_s':0,'vy_body_m_s':0}))
        self.assertEqual(drift({'vx_body_m_s':-10,'vy_body_m_s':0}),180)
    def test_read_and_reject(self):
        with tempfile.TemporaryDirectory() as folder:
            p=pathlib.Path(folder)/'log.csv.gz'
            def write(s):
                with gzip.open(p,'wt') as f:f.write(s)
            write('# metadata\n'+HEADER+'2,1,2,0,10,0,.25,0,.1\n2.01,2,2,0,10,1,.3,0,.2\n')
            r,m=load_log(p);self.assertEqual(len(r),2);self.assertEqual(r[0]['throttle'],.25);self.assertTrue(math.isnan(r[0]['throttle_mapped']));self.assertEqual(m,['# metadata'])
            for data in [HEADER+'2,1,2,0,10,0,.25,0,.1\n2,2,2,0,10,1,.3,0,.2\n',HEADER+'2,nan,2,0,10,0,.25,0,.1\n2.01,2,2,0,10,1,.3,0,.2\n','a,b\n1,2\n']:
                write(data)
                with self.assertRaises(ValueError):load_log(p)
if __name__=='__main__':unittest.main()

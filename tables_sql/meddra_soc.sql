-- MySQL dump 10.13  Distrib 5.5.54, for debian-linux-gnu (x86_64)
--
-- Host: 192.168.122.1    Database: PreventAD
-- ------------------------------------------------------
-- Server version	5.1.73

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Table structure for table `meddra_soc`
--

DROP TABLE IF EXISTS `meddra_soc`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `meddra_soc` (
  `SOC_ID` varchar(255) NOT NULL DEFAULT '',
  `SOC_DESCRIPTION` varchar(255) DEFAULT NULL,
  `SOC_ABBREVIATION` varchar(255) DEFAULT NULL,
  PRIMARY KEY (`SOC_ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `meddra_soc`
--

LOCK TABLES `meddra_soc` WRITE;
/*!40000 ALTER TABLE `meddra_soc` DISABLE KEYS */;
INSERT INTO `meddra_soc` VALUES ('10005329','Blood and lymphatic system disorders','Blood'),('10007541','Cardiac disorders','Card'),('10010331','Congenital, familial and genetic disorders','Cong'),('10013993','Ear and labyrinth disorders','Ear'),('10014698','Endocrine disorders','Endo'),('10015919','Eye disorders','Eye'),('10017947','Gastrointestinal disorders','Gastr'),('10018065','General disorders and administration site conditions','Genrl'),('10019805','Hepatobiliary disorders','Hepat'),('10021428','Immune system disorders','Immun'),('10021881','Infections and infestations','Infec'),('10022117','Injury, poisoning and procedural complications','Inj&P'),('10022891','Investigations','Inv'),('10027433','Metabolism and nutrition disorders','Metab'),('10028395','Musculoskeletal and connective tissue disorders','Musc'),('10029104','Neoplasms benign, malignant and unspecified (incl cysts and polyps)','Neopl'),('10029205','Nervous system disorders','Nerv'),('10036585','Pregnancy, puerperium and perinatal conditions','Preg'),('10037175','Psychiatric disorders','Psych'),('10038359','Renal and urinary disorders','Renal'),('10038604','Reproductive system and breast disorders','Repro'),('10038738','Respiratory, thoracic and mediastinal disorders','Resp'),('10040785','Skin and subcutaneous tissue disorders','Skin'),('10041244','Social circumstances','SocCi'),('10042613','Surgical and medical procedures','Surg'),('10047065','Vascular disorders','Vasc'),('10077536','Product issues','Prod'),('not_answered','Not answered','');
/*!40000 ALTER TABLE `meddra_soc` ENABLE KEYS */;
UNLOCK TABLES;
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed on 2017-04-24 14:42:24
